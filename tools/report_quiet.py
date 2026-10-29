#!/usr/bin/env python3
"""Run `objdiff-cli report generate` without its cross-section pairing warnings.

A linked effect module keeps its first functions (_prolog, _epilog, _unresolved and any function the
module puts there) in .init; dtk's split of the original has them in .text. The identity
symbol_mappings that tools/project.py writes into objdiff.json pair them anyway, and the report
scores them, but objdiff logs one warning per pairing ("Failed to find right side symbol for paired
left side symbol ... in section .text", about 960 per report). Only those lines are dropped; every
other line and the exit code pass through.
"""

import subprocess
import sys

HARMLESS = b"Failed to find right side symbol for paired left side symbol "


def main() -> int:
    proc = subprocess.Popen(sys.argv[1:], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    assert proc.stdout is not None
    for line in proc.stdout:
        if HARMLESS not in line:
            sys.stdout.buffer.write(line)
    sys.stdout.buffer.flush()
    return proc.wait()


if __name__ == "__main__":
    sys.exit(main())
