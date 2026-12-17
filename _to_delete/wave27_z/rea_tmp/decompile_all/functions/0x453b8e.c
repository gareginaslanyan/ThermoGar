// rea decompile_all
// name: phase_properties
// address: 0x453b8e
// body: available
// range: 0x453b8e-0x454b3f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x00453ee5) */
/* WARNING: Removing unreachable block (ram,0x00453d65) */
/* WARNING: Removing unreachable block (ram,0x00453d7c) */
/* WARNING: Removing unreachable block (ram,0x00453d7a) */
/* WARNING: Removing unreachable block (ram,0x00453c5f) */
/* WARNING: Removing unreachable block (ram,0x00453c66) */
/* WARNING: Removing unreachable block (ram,0x00453c75) */
/* WARNING: Removing unreachable block (ram,0x00453c7c) */
/* WARNING: Removing unreachable block (ram,0x00453c87) */
/* WARNING: Removing unreachable block (ram,0x00453caa) */
/* WARNING: Removing unreachable block (ram,0x00453ca8) */
/* WARNING: Removing unreachable block (ram,0x00453cf3) */
/* WARNING: Removing unreachable block (ram,0x00453cfa) */
/* WARNING: Removing unreachable block (ram,0x00453e5d) */
/* WARNING: Removing unreachable block (ram,0x00453e74) */
/* WARNING: Removing unreachable block (ram,0x00453e7a) */
/* WARNING: Removing unreachable block (ram,0x00453e86) */
/* WARNING: Removing unreachable block (ram,0x00453e72) */
/* WARNING: Removing unreachable block (ram,0x004540a0) */
/* WARNING: Removing unreachable block (ram,0x00454255) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* phase_properties */

undefined4 __cdecl phase_properties(void)

{
  double dVar1;
  longlong lVar2;
  uint uVar3;
  size_t unaff_EBP;
  float10 fVar4;
  uint uStack00000008;
  int iStack0000000c;
  int local_acb4;
  double adStackY_acac [4206];
  double adStackY_293c [146];
  double adStackY_24ac [146];
  double adStackY_201c [146];
  double local_1b8c [30];
  undefined8 local_1a9c [30];
  double adStackY_19ac [146];
  double adStackY_151c [146];
  double adStackY_108c [146];
  double adStackY_bfc [146];
  double adStackY_76c [146];
  double local_2dc;
  double local_2d4;
  double local_2cc;
  double local_2c4;
  double local_2bc;
  double local_2b4;
  double local_2ac;
  double local_2a4;
  int aiStackY_29c [150];
  int local_44;
  undefined4 local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  undefined4 uStackY_8;
  
  uStackY_8 = 0x453b9b;
  __alloca(unaff_EBP);
  uStack00000008 = _ncomp;
  _scheil_flag = 1;
  local_2b4 = 0.0;
  local_2cc = 0.0;
  local_2a4 = 0.0;
  local_2d4 = 0.0;
  local_14 = 0;
  local_40 = 1;
  uStackY_8 = 0x453c04;
  convert_at_wt();
  local_2dc = __total_weight;
  for (local_10 = 1; local_10 <= _npha2; local_10 = local_10 + 1) {
    if ((&_phapre)[local_10] == 1) {
      aiStackY_29c[local_10] = 1;
    }
    (&_phapre)[local_10] = 0;
  }
  iStack0000000c = 0;
  for (local_10 = 1; uVar3 = _ncomp, dVar1 = (double)((ulonglong)uStack00000008 << 0x20),
      local_10 <= _npha; local_10 = local_10 + 1) {
    for (local_18 = 1; local_18 <= (int)_ncomp; local_18 = local_18 + 1) {
      local_1a9c[local_18] = *(undefined8 *)((local_18 * 0x20 + local_10) * 8 + iStack0000000c);
    }
    iStack0000000c = local_14;
    uStack00000008 = _ncomp;
    uStackY_8 = 0x453df3;
    convert_at_wt();
    adStackY_151c[local_10] = (*(double *)(local_10 * 8 + uVar3) * __total_weight) / local_2dc;
    for (local_18 = 1; local_18 <= (int)_ncomp; local_18 = local_18 + 1) {
      adStackY_acac[local_18 * 0x1d + local_10] = local_1b8c[local_18];
    }
  }
  local_acb4 = 0;
  do {
    local_acb4 = local_acb4 + 1;
    if ((_step_correct == '\0') || (local_acb4 != 1)) {
      __t = __t + __tstepsz;
    }
    else {
      __t = __tend_virtual - __tstepsz;
    }
    local_2b4 = 0.0;
    local_2cc = 0.0;
    local_2a4 = 0.0;
    local_2d4 = 0.0;
    for (local_10 = 1; local_10 <= _npha2; local_10 = local_10 + 1) {
      (&_phapre)[local_10] = 0;
    }
    if (__t - 298.15 < 0.001) {
      __t = 298.15;
      _exit_flag = '\x01';
    }
    local_44 = 0;
    for (local_10 = 1; uStack00000008 = (uint)((ulonglong)dVar1 >> 0x20), local_10 <= _npha2;
        local_10 = local_10 + 1) {
      if (aiStackY_29c[local_10] == 1) {
        (&_phapre)[local_10] = 1;
        (&_phapre)[local_10] = 1;
        local_44 = local_44 + 1;
        for (local_18 = 1; local_18 <= (int)_ncomp; local_18 = local_18 + 1) {
          dVar1 = *(double *)((local_18 * 0x20 + local_44) * 8 + iStack0000000c);
          if ((dVar1 != 0.0) || (NAN(dVar1))) {
            local_1a9c[local_18] =
                 *(undefined8 *)((local_18 * 0x20 + local_44) * 8 + iStack0000000c);
          }
          else {
            local_1a9c[local_18] = 0;
          }
        }
        uStackY_8 = 0x4540fd;
        mphase_short();
        local_2bc = __h;
        __t = __t + 0.1;
        uStackY_8 = 0x454133;
        mphase_short();
        uVar3 = _ncomp;
        local_2c4 = __h;
        __t = __t - 0.1;
        __cp = (__h - local_2bc) / 0.1;
        local_2ac = __h - __t * __s;
        adStackY_76c[local_44] = __cp;
        adStackY_108c[local_44] = __h;
        adStackY_bfc[local_44] = local_2ac;
        adStackY_19ac[local_44] = __s;
        local_14 = 0;
        iStack0000000c = 0;
        uStackY_8 = 0x4541fe;
        convert_at_wt();
        adStackY_201c[local_44] = adStackY_bfc[local_44] / __total_weight;
        adStackY_24ac[local_44] = adStackY_108c[local_44] / __total_weight;
        adStackY_293c[local_44] = adStackY_19ac[local_44] / __total_weight;
        dVar1 = (double)((ulonglong)uVar3 << 0x20);
        (&_phapre)[local_10] = 0;
      }
    }
    local_44 = 0;
    for (local_10 = 1; local_10 <= _npha2; local_10 = local_10 + 1) {
      if (aiStackY_29c[local_10] == 1) {
        local_44 = local_44 + 1;
        local_2b4 = local_2b4 + adStackY_bfc[local_44] * *(double *)(local_44 * 8 + uStack00000008);
        local_2cc = local_2cc + adStackY_108c[local_44] * *(double *)(local_44 * 8 + uStack00000008)
        ;
        local_2a4 = local_2a4 + adStackY_76c[local_44] * *(double *)(local_44 * 8 + uStack00000008);
        local_2d4 = local_2d4 + adStackY_19ac[local_44] * *(double *)(local_44 * 8 + uStack00000008)
        ;
      }
    }
    uStackY_8 = 0x45438f;
    fprintf();
    uStackY_8 = 0x4543a4;
    fprintf();
    uStackY_8 = 0x4543c3;
    fprintf();
    uStackY_8 = 0x4543e2;
    fprintf();
    uStackY_8 = 0x454401;
    fprintf();
    uStackY_8 = 0x454420;
    fprintf();
    uStackY_8 = 0x45443f;
    fprintf();
    uStackY_8 = 0x45445e;
    fprintf();
    uStackY_8 = 0x454483;
    fprintf();
    uStackY_8 = 0x4544a8;
    fprintf();
    uStackY_8 = 0x4544cd;
    fprintf();
    dVar1 = local_2a4 / local_2dc;
    uStackY_8 = 0x4544f2;
    fprintf();
    for (local_18 = 1; local_18 <= _ncomp2; local_18 = local_18 + 1) {
      iStack0000000c = 0;
      dVar1 = 0.0;
      uStackY_8 = 0x45452d;
      fprintf();
    }
    uStackY_8 = 0x454549;
    fprintf();
    local_44 = 0;
    for (local_10 = 1; uStack00000008 = (uint)((ulonglong)dVar1 >> 0x20), local_10 <= _npha2;
        local_10 = local_10 + 1) {
      if (aiStackY_29c[local_10] == 1) {
        local_44 = local_44 + 1;
        lVar2 = *(longlong *)(local_44 * 8 + uStack00000008);
        iStack0000000c = (int)((ulonglong)lVar2 >> 0x20);
        dVar1 = (double)(lVar2 << 0x20);
        uStackY_8 = 0x4545b4;
        fprintf();
      }
    }
    uStackY_8 = 0x4545d0;
    fprintf();
    local_44 = 0;
    for (local_10 = 1; local_10 <= _npha2; local_10 = local_10 + 1) {
      if (aiStackY_29c[local_10] == 1) {
        local_44 = local_44 + 1;
        iStack0000000c = (int)((ulonglong)adStackY_151c[local_44] >> 0x20);
        uStackY_8 = 0x454635;
        fprintf();
      }
    }
    for (local_10 = 1; local_10 <= _npha2; local_10 = local_10 + 1) {
      (&_phapre)[local_10] = aiStackY_29c[local_10];
    }
    uStackY_8 = 0x45466e;
    resetp();
    uStackY_8 = 0x454673;
    s_to_c();
    _nsc = 10;
    uStackY_8 = 0x454690;
    eqcalc();
    local_44 = 0;
    local_34 = 1;
    for (local_10 = 1; local_10 <= _npha2; local_10 = local_10 + 1) {
      if (aiStackY_29c[local_10] == 1) {
        local_44 = local_44 + 1;
        uStackY_8 = 0x454703;
        fprintf();
        uStackY_8 = 0x45473b;
        fprintf();
        uStackY_8 = 0x454773;
        fprintf();
        uStackY_8 = 0x4547ab;
        fprintf();
        uStackY_8 = 0x4547e3;
        fprintf();
        iStack0000000c = (int)((ulonglong)adStackY_293c[local_44] >> 0x20);
        uStackY_8 = 0x45481b;
        fprintf();
        uStackY_8 = 0x454830;
        fprintf();
        local_3c = 0;
        local_20 = *(int *)(&DAT_00530ba8 + *(int *)(&_jpha2 + local_10 * 4) * 0x28);
        local_24 = local_20 + *(int *)(&DAT_00530ba4 + *(int *)(&_jpha2 + local_10 * 4) * 0x28) + -1
        ;
        for (local_1c = local_20; local_1c <= local_24; local_1c = local_1c + 1) {
          local_3c = local_3c + 1;
          local_28 = *(int *)(&DAT_0053ee68 + local_1c * 0x1c);
          local_2c = local_28 + *(int *)(&DAT_0053ee64 + local_1c * 0x1c) + -1;
          local_38 = (local_2c + local_34) - local_28;
          for (local_30 = local_34; local_30 <= local_38; local_30 = local_30 + 1) {
            if ((*(double *)(&_conc + local_30 * 8) != 0.0) ||
               (NAN(*(double *)(&_conc + local_30 * 8)))) {
              iStack0000000c = local_3c;
              uStackY_8 = 0x45494d;
              fprintf();
            }
          }
          local_34 = ((local_2c + local_34) - local_28) + 1;
        }
        uStackY_8 = 0x454980;
        fprintf();
        for (local_18 = 1; local_18 <= (int)_ncomp; local_18 = local_18 + 1) {
          dVar1 = *(double *)((local_18 * 0x20 + local_44) * 8 + iStack0000000c);
          if ((dVar1 != 0.0) || (NAN(dVar1))) {
            iStack0000000c = (int)*(undefined8 *)((local_18 * 0x20 + local_44) * 8 + iStack0000000c)
            ;
            uStackY_8 = 0x454a0d;
            fprintf();
          }
        }
        uStackY_8 = 0x454a2c;
        fprintf();
        for (local_18 = 1; local_18 <= (int)_ncomp; local_18 = local_18 + 1) {
          if ((adStackY_acac[local_18 * 0x1d + local_44] != 0.0) ||
             (NAN(adStackY_acac[local_18 * 0x1d + local_44]))) {
            iStack0000000c = SUB84(adStackY_acac[local_18 * 0x1d + local_44],0);
            uStackY_8 = 0x454abf;
            fprintf();
          }
        }
      }
    }
    uStackY_8 = 0x454ae8;
    fprintf();
    uStackY_8 = 0x454b01;
    fVar4 = (float10)temp_output();
    dVar1 = (double)fVar4;
    uStackY_8 = 0x454b1c;
    printf();
    uStackY_8 = 0x454b2c;
    fflush();
  } while (_exit_flag == '\0');
  return 0;
}

