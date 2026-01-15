    .align 2
    .text
    .global dl_esp32p4_cfg_misalign
    .type   dl_esp32p4_cfg_misalign, @function
dl_esp32p4_cfg_misalign:

    # a0: bool store
    # a1: bool load

    slli a1, a1, 1
    add a0, a0, a1
    esp.movx.r.cfg a1
    li a2, 0xfffffffc
    and a1, a1, a2
    or a1, a1, a0
    esp.movx.w.cfg a1
    ret

    .align 2
    .text
    .global dl_esp32p4_get_cfg
    .type   dl_esp32p4_get_cfg, @function
dl_esp32p4_get_cfg:

    # a0: uint32_t

    esp.movx.r.cfg a0
    ret
