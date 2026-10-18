/* _epilog: releases the effect light slot 3, then stops the model camera (cam_stop_model_cam). */
void _epilog(void)
{
    light_end(3);
    fn_800A4B94(3);
    cam_stop_model_cam();
}
