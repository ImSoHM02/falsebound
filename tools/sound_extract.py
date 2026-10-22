#!/usr/bin/env python3
"""
Sound extractor for Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4): decode the game's sounds to WAV files.

Reads the user's own disc image (--disc, the GameCube .iso) or a folder holding the extracted disc files (--files, the folder
with sd_intr/ and sd_strm/). Nothing is written next to the input; output goes only to the directory given with --out.

Sound files (docs/game-engine.md section 6):
  sd_intr/grp.pac    0x300-byte header of 192 big-endian u32 bank offsets (0 = unused). Each bank: a 0x6020-byte header
                     (u32 data size, s32 sound count, 0x18 bytes, 256 SndSound entries of 0x60 bytes) followed by the sample
                     data that the driver copies to ARAM. Bank 0 = the music layers of group 7, banks 1..0xBB = monster id + 1,
                     bank 0xBC = the common bank of group 0 (interface, item and cut-scene sounds).
  sd_intr/system.grp one bank in the same layout (64 sounds), read by nothing in main.dol.
  sd_strm/str.pac    0x160-byte header of 88 u32 stream offsets; each stream: a 0xE0-byte header (u32 data size, two SndSound
                     entries of which the first is used) and the ADPCM data. Stereo music is a pair of mono entries (2n, 2n + 1)
                     that the sound event scripts start together on two voices (left first).

SndSound (0x60 bytes, include/sound/driver_state.h): +0x00 u32 sample count, +0x04 u32 nibble count, +0x08 sample rate,
+0x0C loop flag, +0x0E AX format (0 DSP-ADPCM, 10 PCM16, 25 PCM8), +0x10 loop, +0x14 end, +0x18 start address (ADPCM:
nibble addresses relative to the bank's or stream's data, frame header nibbles included), +0x1C 16 s16 coefficients, +0x3C gain,
+0x3E predictor/scale, +0x40/+0x42 history yn1/yn2, +0x44..+0x48 loop predictor/scale and history, +0x4C priority, +0x4E volume,
+0x50 pan (0 left .. 0x80 right), +0x52 surround. The sample count is the length to decode: a grp.pac sound's end address is
one nibble past its last sample (a looping one's is the last sample), and a stream's end address is not the end of its data (the
data runs on to the nibble count at +0x04).

DSP-ADPCM: frames of 8 bytes, one header byte (predictor in the high nibble selects a coefficient pair, 1 << low nibble is the
scale) and 14 signed 4-bit samples; sample = clamp16((nibble * scale * 2048 + 1024 + c1 * yn1 + c2 * yn2) >> 11).

WAV files are 16-bit PCM at each sound's own sample rate; a looping sound gets a 'smpl' chunk with its loop start and end.

Examples:
  python tools/sound_extract.py --disc game/disc.iso --list
  python tools/sound_extract.py --disc game/disc.iso --out out/ --bank 0xBC
  python tools/sound_extract.py --disc game/disc.iso --out out/ --stream 2 --stereo     (entries 2 and 3 as one stereo file)
  python tools/sound_extract.py --disc game/disc.iso --out out/ --select grp:0xBC:5,str:44,sys:3
  python tools/sound_extract.py --check [--disc game/disc.iso] [--compare dump.wav --stream 2 --stereo]
"""
import argparse
import math
import os
import struct
import sys
import wave

GRP_PATH = "sd_intr/grp.pac"
SYS_PATH = "sd_intr/system.grp"
STR_PATH = "sd_strm/str.pac"
GRP_BANKS = 192
STR_ENTRIES = 88
BANK_HEADER = 0x6020
STREAM_HEADER = 0xE0
SOUND_SIZE = 0x60

FORMAT_ADPCM = 0
FORMAT_PCM16 = 10
FORMAT_PCM8 = 25


# ---------------------------------------------------------------------------------------------------------------- input

class DiscReader:
    """Reads files by path from a GameCube disc image through its FST (offset at 0x424, size at 0x428)."""

    def __init__(self, path):
        self.f = open(path, "rb")
        self.f.seek(0)
        gid = self.f.read(6)
        self.game_id = gid.decode("ascii", "replace")
        self.f.seek(0x424)
        fst_off, fst_size = struct.unpack(">II", self.f.read(8))
        self.f.seek(fst_off)
        fst = self.f.read(fst_size)
        count = struct.unpack(">I", fst[8:12])[0]
        names = fst[count * 12:]
        self.files = {}
        # walk the directory tree: entry i is a directory when its type byte is 1; its third word is the index past its end
        stack = [(count, "")]
        i = 1
        while i < count:
            while stack and i >= stack[-1][0]:
                stack.pop()
            w0, w1, w2 = struct.unpack(">III", fst[i * 12:i * 12 + 12])
            noff = w0 & 0xFFFFFF
            end = names.index(b"\0", noff)
            name = names[noff:end].decode("ascii", "replace")
            prefix = stack[-1][1] if stack else ""
            if w0 >> 24:
                stack.append((w2, prefix + name + "/"))
            else:
                self.files[(prefix + name).lower()] = (w1, w2)
            i += 1

    def read(self, rel):
        key = rel.lower()
        if key not in self.files:
            raise FileNotFoundError(rel)
        off, size = self.files[key]
        self.f.seek(off)
        return self.f.read(size)


class FolderReader:
    """Reads extracted disc files from a folder (the disc's files/ directory)."""

    def __init__(self, path):
        self.root = path
        self.game_id = "?"

    def read(self, rel):
        p = os.path.join(self.root, *rel.split("/"))
        if not os.path.exists(p):
            # case-insensitive fallback
            cur = self.root
            for part in rel.split("/"):
                hits = [n for n in os.listdir(cur) if n.lower() == part.lower()]
                if not hits:
                    raise FileNotFoundError(rel)
                cur = os.path.join(cur, hits[0])
            p = cur
        with open(p, "rb") as f:
            return f.read()


# ---------------------------------------------------------------------------------------------------------------- formats

class Sound:
    """One SndSound entry plus where its data lives."""

    def __init__(self, raw, data, data_off, origin):
        self.raw = raw
        self.data = data          # the whole file (bytes)
        self.data_off = data_off  # file offset of the sample data that addresses are relative to
        self.origin = origin      # e.g. ("grp", bank, index)
        (self.samples, self.nibbles, self.rate, self.loop_flag, self.format,
         self.loop_addr, self.end_addr, self.start_addr) = struct.unpack(">IIIHHIII", raw[0:0x1C])
        self.coef = struct.unpack(">16h", raw[0x1C:0x3C])
        (self.gain, self.ps, self.yn1, self.yn2, self.loop_ps, self.loop_yn1, self.loop_yn2) = \
            struct.unpack(">Hhhh" "Hhh", raw[0x3C:0x4A]) if False else struct.unpack(">HHhhHhh", raw[0x3C:0x4A])
        (self.priority, self.volume, self.pan, self.span) = struct.unpack(">HHHH", raw[0x4C:0x54])

    def empty(self):
        return self.rate == 0 and self.end_addr == 0 and self.start_addr == 0

    def length_s(self):
        return self.samples / self.rate if self.rate else 0.0

    def decode(self):
        """Returns (pcm list of ints, loop start sample or None, loop end sample or None)."""
        if self.format == FORMAT_ADPCM:
            # the sample count is authoritative: the end address is one nibble past the last sample in grp.pac banks,
            # and in str.pac it is not the data end at all (the data runs on to the nibble count)
            return decode_adpcm(self.data, self.data_off, self.start_addr, self.samples, self.coef, self.yn1, self.yn2,
                                self.loop_addr if self.loop_flag else None)
        if self.format == FORMAT_PCM16:
            base = self.data_off
            pcm = [struct.unpack_from(">h", self.data, base + 2 * a)[0] for a in range(self.start_addr, self.end_addr + 1)]
            ls = self.loop_addr - self.start_addr if self.loop_flag else None
            return pcm, ls, (len(pcm) - 1) if self.loop_flag else None
        if self.format == FORMAT_PCM8:
            base = self.data_off
            pcm = [struct.unpack_from(">b", self.data, base + a)[0] << 8 for a in range(self.start_addr, self.end_addr + 1)]
            ls = self.loop_addr - self.start_addr if self.loop_flag else None
            return pcm, ls, (len(pcm) - 1) if self.loop_flag else None
        raise ValueError("unknown AX format %d" % self.format)


def nibble_to_sample(addr, start):
    """Sample index of nibble address `addr` counted from nibble address `start` (both point at sample nibbles)."""
    def absolute(a):
        return (a // 16) * 14 + (a % 16) - 2
    return absolute(addr) - absolute(start)


def decode_adpcm(data, base, start, count, coef, yn1, yn2, loop_addr=None):
    """Decode `count` samples of GameCube DSP-ADPCM from nibble address `start` (relative to byte `base`)."""
    out = []
    a = start
    scale = 1
    c1 = c2 = 0
    if a % 16 >= 2:
        hdr = data[base + (a // 16) * 8]
        scale = 1 << (hdr & 0xF)
        c1, c2 = coef[(hdr >> 4 & 7) * 2], coef[(hdr >> 4 & 7) * 2 + 1]
    while len(out) < count:
        m = a % 16
        if m < 2:
            # frame header byte: the next frame's predictor/scale
            hdr = data[base + (a // 16) * 8]
            scale = 1 << (hdr & 0xF)
            c1, c2 = coef[(hdr >> 4 & 7) * 2], coef[(hdr >> 4 & 7) * 2 + 1]
            a = (a // 16) * 16 + 2
            continue
        b = data[base + (a >> 1)]
        n = (b >> 4) if (a & 1) == 0 else (b & 0xF)
        if n >= 8:
            n -= 16
        v = (n * scale * 2048 + 1024 + c1 * yn1 + c2 * yn2) >> 11
        if v > 32767:
            v = 32767
        elif v < -32768:
            v = -32768
        yn2 = yn1
        yn1 = v
        out.append(v)
        a += 1
    ls = nibble_to_sample(loop_addr, start) if loop_addr is not None else None
    le = (len(out) - 1) if loop_addr is not None else None
    return out, ls, le


def parse_grp_bank(blob, bank_off, origin_kind, bank_id):
    """Sounds of one bank (a list, None for empty slots past the count)."""
    size, count = struct.unpack_from(">Ii", blob, bank_off)
    sounds = []
    for i in range(max(0, min(count, 256))):
        raw = blob[bank_off + 0x20 + i * SOUND_SIZE:bank_off + 0x20 + (i + 1) * SOUND_SIZE]
        sounds.append(Sound(raw, blob, bank_off + BANK_HEADER, (origin_kind, bank_id, i)))
    return size, count, sounds


def load_grp(reader):
    blob = reader.read(GRP_PATH)
    offs = struct.unpack_from(">%dI" % GRP_BANKS, blob, 0)
    banks = {}
    for b, o in enumerate(offs):
        if o:
            banks[b] = parse_grp_bank(blob, o, "grp", b)
    return blob, offs, banks


def load_system_grp(reader):
    blob = reader.read(SYS_PATH)
    return blob, parse_grp_bank(blob, 0, "sys", 0)


def load_str(reader):
    blob = reader.read(STR_PATH)
    offs = struct.unpack_from(">%dI" % STR_ENTRIES, blob, 0)
    streams = {}
    for e, o in enumerate(offs):
        if o:
            size = struct.unpack_from(">I", blob, o)[0]
            raw = blob[o + 0x20:o + 0x20 + SOUND_SIZE]
            streams[e] = (size, Sound(raw, blob, o + STREAM_HEADER, ("str", e, 0)))
    return blob, offs, streams


# ---------------------------------------------------------------------------------------------------------------- output

def write_wav(path, channels, rate, loop=None):
    """channels: list of PCM lists (1 = mono, 2 = left, right). loop = (start, end) sample indices or None."""
    n = max(len(c) for c in channels)
    chans = [c + [0] * (n - len(c)) for c in channels]
    frames = bytearray()
    if len(chans) == 1:
        frames = struct.pack("<%dh" % n, *chans[0])
    else:
        inter = [0] * (n * len(chans))
        for k, c in enumerate(chans):
            inter[k::len(chans)] = c
        frames = struct.pack("<%dh" % len(inter), *inter)
    nch = len(chans)
    fmt = struct.pack("<HHIIHH", 1, nch, rate, rate * nch * 2, nch * 2, 16)
    chunks = [b"fmt " + struct.pack("<I", len(fmt)) + fmt]
    if loop is not None and loop[0] is not None:
        period = int(round(1e9 / rate)) if rate else 0
        smpl = struct.pack("<9I", 0, 0, period, 60, 0, 0, 0, 1, 0)
        smpl += struct.pack("<6I", 0, 0, max(0, loop[0]), max(0, loop[1]), 0, 0)
        chunks.append(b"smpl" + struct.pack("<I", len(smpl)) + smpl)
    chunks.append(b"data" + struct.pack("<I", len(frames)) + bytes(frames))
    body = b"WAVE" + b"".join(chunks)
    with open(path, "wb") as f:
        f.write(b"RIFF" + struct.pack("<I", len(body)) + body)


def describe(s):
    loop = ("loop %d-%d" % (nibble_to_sample(s.loop_addr, s.start_addr), s.samples - 1)) if s.loop_flag else "one-shot"
    return "%7.3f s  %5d Hz  fmt %2d  %s  vol %d pan %d prio %d" % (s.length_s(), s.rate, s.format, loop, s.volume, s.pan,
                                                                    s.priority)


def name_of(origin):
    kind, a, b = origin
    if kind == "grp":
        return "grp_bank%02X_s%03d" % (a, b)
    if kind == "sys":
        return "systemgrp_s%03d" % b
    return "str_e%02d" % a


def extract_one(s, outdir, base=None):
    pcm, ls, le = s.decode()
    path = os.path.join(outdir, (base or name_of(s.origin)) + ".wav")
    write_wav(path, [pcm], s.rate, (ls, le) if ls is not None else None)
    return path, len(pcm)


def extract_stereo(left, right, outdir, base):
    pl, ls, le = left.decode()
    pr, _, _ = right.decode()
    path = os.path.join(outdir, base + ".wav")
    write_wav(path, [pl, pr], left.rate, (ls, le) if ls is not None else None)
    return path, max(len(pl), len(pr))


# ---------------------------------------------------------------------------------------------------------------- checks

def selftest():
    """Decoder test vectors that do not need the disc. Returns a list of failures."""
    fails = []
    coef = (2048, 0) + (0,) * 14   # predictor 0: yn1 * 1.0
    # one frame: header 0x00 (pred 0, scale 1), nibbles 1, 2, -1 (0xF), then 0
    frame = bytes([0x00, 0x12, 0xF0, 0, 0, 0, 0, 0])
    pcm, _, _ = decode_adpcm(frame, 0, 2, 14, coef, 0, 0)
    exp = [1, 3, 2] + [2] * 11
    if pcm != exp:
        fails.append("adpcm vector 1: %r" % pcm[:5])
    # scale 1 << 4 = 16 with the second coefficient pair (pred 1: c1 = 0, c2 = 2048 -> yn2), history carried in
    coef2 = (0, 0, 0, 2048) + (0,) * 12
    frame = bytes([0x14, 0x10, 0, 0, 0, 0, 0, 0])
    pcm, _, _ = decode_adpcm(frame, 0, 2, 4, coef2, 100, 50)
    if pcm != [66, 100, 66, 100]:
        fails.append("adpcm vector 2: %r" % pcm)
    # two frames: the header nibbles are skipped and the second frame's header is used
    frame = bytes([0x00, 0x10] + [0] * 6 + [0x02, 0x70] + [0] * 6)
    pcm, _, _ = decode_adpcm(frame, 0, 2, 15, coef, 0, 0)
    if len(pcm) != 15 or pcm[13] != 1 or pcm[14] != 1 + 28:
        fails.append("adpcm vector 3: len %d tail %r" % (len(pcm), pcm[12:]))
    # nibble -> sample arithmetic
    if nibble_to_sample(0x12, 0x2) != 14 or nibble_to_sample(0x1F, 0x2) != 27:
        fails.append("nibble_to_sample")
    # clamping
    frame = bytes([0x0B, 0x77] + [0x77] * 6)
    pcm, _, _ = decode_adpcm(frame, 0, 2, 14, coef, 32000, 0)
    if max(pcm) != 32767:
        fails.append("clamp")
    return fails


def disc_checks(reader):
    """Structural checks on the user's files: header sizes, sample counts, decoded lengths. Returns (lines, failures)."""
    lines, fails = [], []
    blob, offs, banks = load_grp(reader)
    used = [b for b in range(GRP_BANKS) if offs[b]]
    end = 0
    for b in used:
        size, count, sounds = banks[b]
        e = offs[b] + BANK_HEADER + size
        end = max(end, e)
        nxt = [o for o in offs if o > offs[b]]
        if nxt and e != min(nxt):
            fails.append("grp bank 0x%02X ends at 0x%X, next bank at 0x%X" % (b, e, min(nxt)))
    if end != len(blob):
        fails.append("grp.pac: banks end at 0x%X, file is 0x%X" % (end, len(blob)))
    total = sum(banks[b][1] for b in used)
    lines.append("grp.pac: %d banks, %d sounds, file 0x%X" % (len(used), total, len(blob)))
    bad = 0
    nsounds = 0
    for b in used:
        for s in banks[b][2]:
            nsounds += 1
            if s.empty():
                continue
            if s.format == FORMAT_ADPCM:
                # the end address is one past the last sample (a looping sound: the last sample itself)
                n = nibble_to_sample(s.end_addr, s.start_addr)
                if n != s.samples and not (s.loop_flag and n == s.samples - 1):
                    bad += 1
                if (s.start_addr // 16) * 8 + (s.samples + 13) // 14 * 8 > banks[b][0]:
                    fails.append("grp 0x%02X/%d: data past the bank" % (b, s.origin[2]))
    if bad:
        fails.append("grp: %d sounds whose sample count disagrees with their addresses" % bad)
    sblob, soffs, streams = load_str(reader)
    lines.append("str.pac: %d streams, file 0x%X" % (len(streams), len(sblob)))
    for e, (size, s) in streams.items():
        # streams: the second word (nibble count) covers the samples; the data is the frames of the samples
        n = nibble_to_sample(s.nibbles, s.start_addr)
        if abs(n - s.samples) > 2:   # a frame-end rounding of the nibble count
            fails.append("str %d: sample count %d vs nibble count %d" % (e, s.samples, n))
        if (s.samples + 13) // 14 * 8 > size:
            fails.append("str %d: samples past its data" % e)
    try:
        yblob, (ysize, ycount, ysounds) = load_system_grp(reader)
        if BANK_HEADER + ysize != len(yblob):
            fails.append("system.grp: header size 0x%X + 0x6020 vs file 0x%X" % (ysize, len(yblob)))
        lines.append("system.grp: %d sounds" % ycount)
    except FileNotFoundError:
        lines.append("system.grp: not found")
    # decode a sample of sounds fully and check the decoded length
    probe = [banks[0xBC][2][i] for i in range(min(8, banks[0xBC][1]))] if 0xBC in banks else []
    for s in probe:
        pcm, _, _ = s.decode()
        if len(pcm) != s.samples:
            fails.append("%s: decoded %d samples, header says %d" % (name_of(s.origin), len(pcm), s.samples))
    lines.append("decoded %d probe sounds" % len(probe))
    return lines, fails


def read_wav_mono_float(path):
    with wave.open(path, "rb") as w:
        n, ch, rate, sw = w.getnframes(), w.getnchannels(), w.getframerate(), w.getsampwidth()
        raw = w.readframes(n)
    if sw != 2:
        raise ValueError("only 16-bit WAV dumps are supported")
    v = struct.unpack("<%dh" % (len(raw) // 2), raw)
    chans = [v[k::ch] for k in range(ch)]
    return chans, rate


def envelope(x, rate, hop_s=0.01):
    hop = max(1, int(rate * hop_s))
    out = []
    for i in range(0, len(x) - hop, hop):
        seg = x[i:i + hop]
        out.append(math.sqrt(sum(s * s for s in seg) / hop))
    return out


def best_corr(a, b, max_lag):
    """Normalised correlation of envelope b against envelope a at the best lag (b starting `lag` steps into a,
    0 <= lag <= max_lag). Uses numpy when it is installed."""
    try:
        import numpy as np
    except ImportError:
        np = None
    best = (-2.0, 0)
    n = len(b)
    if np is not None:
        A = np.asarray(a, dtype=np.float64)
        B = np.asarray(b, dtype=np.float64)
        B = B - B.mean()
        sb = math.sqrt(float((B * B).sum()))
        for lag in range(0, min(max_lag, len(A) - n) + 1):
            x = A[lag:lag + n]
            x = x - x.mean()
            sx = math.sqrt(float((x * x).sum()))
            if sx > 0 and sb > 0:
                c = float((x * B).sum()) / (sx * sb)
                if c > best[0]:
                    best = (c, lag)
        return best
    mb = sum(b) / n
    yb = [q - mb for q in b]
    syy = sum(q * q for q in yb)
    for lag in range(0, min(max_lag, len(a) - n) + 1):
        x = a[lag:lag + n]
        mx = sum(x) / n
        sxx = sum((p - mx) ** 2 for p in x)
        if sxx > 0 and syy > 0:
            c = sum((p - mx) * q for p, q in zip(x, yb)) / math.sqrt(sxx * syy)
            if c > best[0]:
                best = (c, lag)
    return best


def compare_with_dump(decoded_chans, rate, dump_path, offset=5.0, window=4.0):
    """Find a window of a decoded sound (`window` seconds from `offset` into it) in a recorded stereo dump (the PC port's
    --audio-wav output or an emulator's audio dump) and return (waveform correlation, where the sound starts in the dump in s, gain)
    per channel. The decoded sound is resampled linearly to the dump's rate and searched by FFT cross-correlation (needs numpy);
    without numpy the loudness envelopes are compared instead (a weaker test; the gain is then None)."""
    chans, drate = read_wav_mono_float(dump_path)
    try:
        import numpy as np
    except ImportError:
        np = None
    res = []
    for k, ref in enumerate(decoded_chans):
        d = chans[min(k, len(chans) - 1)]
        if np is None:
            ea = envelope(list(d), drate)
            eb = envelope(ref[:int(rate * 20.0)], rate)
            c, lag = best_corr(ea, eb, min(len(ea), 12000))
            res.append((c, lag * 0.01, None))
            continue
        pcm = np.asarray(ref, dtype=np.float64)
        t = np.arange(int(offset * drate), int((offset + window) * drate)) / drate
        tmpl = np.interp(t * rate, np.arange(len(pcm)), pcm)
        seg = np.asarray(d, dtype=np.float64)
        n = 1 << int(math.ceil(math.log2(len(seg) + len(tmpl))))
        cc = np.fft.irfft(np.fft.rfft(seg, n) * np.conj(np.fft.rfft(tmpl, n)), n)[:max(1, len(seg) - len(tmpl))]
        i = int(np.argmax(np.abs(cc)))
        a = seg[i:i + len(tmpl)]
        corr = float(np.dot(a, tmpl) / math.sqrt(float(np.dot(a, a)) * float(np.dot(tmpl, tmpl)) + 1e-9))
        gain = float(np.dot(a, tmpl) / (float(np.dot(tmpl, tmpl)) + 1e-9))
        res.append((corr, i / drate - offset, gain))
    return res


# ---------------------------------------------------------------------------------------------------------------- main

def parse_int(s):
    return int(s, 0)


def main(argv=None):
    ap = argparse.ArgumentParser(description="Decode the sounds of Yu-Gi-Oh! The Falsebound Kingdom (GameCube, USA) to WAV.",
                                 formatter_class=argparse.RawDescriptionHelpFormatter, epilog=__doc__.split("Examples:")[1])
    src = ap.add_mutually_exclusive_group()
    src.add_argument("--disc", help="the GameCube disc image (.iso) to read")
    src.add_argument("--files", help="a folder with the extracted disc files (holding sd_intr/ and sd_strm/)")
    ap.add_argument("--out", help="output directory for WAV files (created)")
    ap.add_argument("--list", action="store_true", help="list every bank sound and stream")
    ap.add_argument("--bank", action="append", type=parse_int, default=[], help="extract every sound of this grp.pac bank")
    ap.add_argument("--all-banks", action="store_true", help="extract every grp.pac sound")
    ap.add_argument("--system-grp", action="store_true", help="extract every sound of sd_intr/system.grp")
    ap.add_argument("--stream", action="append", type=parse_int, default=[], help="extract this str.pac entry")
    ap.add_argument("--all-streams", action="store_true", help="extract every str.pac entry")
    ap.add_argument("--stereo", action="store_true", help="write streams as stereo pairs (2n left, 2n + 1 right)")
    ap.add_argument("--select", help="comma list of grp:<bank>:<index>, sys:<index>, str:<entry> to extract")
    ap.add_argument("--check", action="store_true", help="run the decoder self test (and the disc checks with --disc/--files)")
    ap.add_argument("--compare", help="with --check and one --stream: compare the decoded stream with this recorded WAV dump")
    args = ap.parse_args(argv)

    if args.check:
        fails = selftest()
        print("self test: %s" % ("ok" if not fails else "FAILED"))
        for f in fails:
            print("  " + f)
        reader = None
        if args.disc:
            reader = DiscReader(args.disc)
        elif args.files:
            reader = FolderReader(args.files)
        if reader:
            lines, dfails = disc_checks(reader)
            for ln in lines:
                print("  " + ln)
            print("disc checks: %s" % ("ok" if not dfails else "FAILED"))
            for f in dfails:
                print("  " + f)
            fails += dfails
            if args.compare and args.stream:
                _, _, streams = load_str(reader)
                e = args.stream[0]
                chans = [streams[e][1].decode()[0]]
                if args.stereo and e + 1 in streams:
                    chans.append(streams[e + 1][1].decode()[0])
                res = compare_with_dump(chans, streams[e][1].rate, args.compare)
                for k, (c, start, gain) in enumerate(res):
                    print("  compare stream %d channel %d with %s: correlation %.4f, sound starts at %.2f s of the dump%s" %
                          (e, k, os.path.basename(args.compare), c, start, "" if gain is None else ", gain %.3f" % gain))
        return 1 if fails else 0

    if not (args.disc or args.files):
        ap.error("give --disc or --files (or --check for the self test)")
    reader = DiscReader(args.disc) if args.disc else FolderReader(args.files)

    if args.list:
        _, offs, banks = load_grp(reader)
        for b in sorted(banks):
            size, count, sounds = banks[b]
            print("grp bank 0x%02X: %d sounds, 0x%X bytes of data" % (b, count, size))
            for s in sounds:
                print("  %3d  %s" % (s.origin[2], "empty" if s.empty() else describe(s)))
        try:
            _, (ysize, ycount, ysounds) = load_system_grp(reader)
            print("system.grp: %d sounds, 0x%X bytes of data" % (ycount, ysize))
            for s in ysounds:
                print("  %3d  %s" % (s.origin[2], "empty" if s.empty() else describe(s)))
        except FileNotFoundError:
            pass
        _, soffs, streams = load_str(reader)
        for e in sorted(streams):
            print("str entry %2d: %s" % (e, describe(streams[e][1])))
        return 0

    if not args.out:
        ap.error("give --out <dir> for extraction")
    os.makedirs(args.out, exist_ok=True)
    jobs = []
    _, offs, banks = load_grp(reader)
    for b in (sorted(banks) if args.all_banks else args.bank):
        if b not in banks:
            print("bank 0x%02X is not in grp.pac" % b)
            continue
        jobs += [s for s in banks[b][2] if not s.empty()]
    if args.system_grp:
        jobs += [s for s in load_system_grp(reader)[1][2] if not s.empty()]
    _, soffs, streams = load_str(reader)
    stream_ids = sorted(streams) if args.all_streams else args.stream
    sel_streams = []
    if args.select:
        sysb = None
        for item in args.select.split(","):
            parts = item.strip().split(":")
            if parts[0] == "grp":
                jobs.append(banks[parse_int(parts[1])][2][parse_int(parts[2])])
            elif parts[0] == "sys":
                if sysb is None:
                    sysb = load_system_grp(reader)[1][2]
                jobs.append(sysb[parse_int(parts[1])])
            elif parts[0] == "str":
                sel_streams.append(parse_int(parts[1]))
    stream_ids = list(stream_ids) + sel_streams
    for s in jobs:
        path, n = extract_one(s, args.out)
        print("%s  %s" % (os.path.basename(path), describe(s)))
    done = set()
    for e in stream_ids:
        if e not in streams or e in done:
            continue
        if args.stereo:
            l = e - (e & 1)
            if l in done:
                continue
            if l + 1 in streams:
                path, n = extract_stereo(streams[l][1], streams[l + 1][1], args.out, "str_e%02d-%02d" % (l, l + 1))
                done.update((l, l + 1))
                print("%s  %s" % (os.path.basename(path), describe(streams[l][1])))
                continue
        path, n = extract_one(streams[e][1], args.out)
        done.add(e)
        print("%s  %s" % (os.path.basename(path), describe(streams[e][1])))
    return 0


if __name__ == "__main__":
    sys.exit(main())
