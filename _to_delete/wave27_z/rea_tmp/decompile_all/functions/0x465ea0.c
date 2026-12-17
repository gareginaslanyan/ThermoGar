// rea decompile_all
// name: nnfc_
// address: 0x465ea0
// body: available
// range: 0x465ea0-0x4668ab inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* nnfc_ */

undefined4 __cdecl
nnfc_(int *param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7,
     int param_8,int param_9,int *param_10,int param_11,int param_12,int param_13,int param_14,
     int param_15,int *param_16,int param_17,int param_18,int param_19,int param_20,int param_21,
     int param_22,int param_23,int param_24,int *param_25)

{
  int *piVar1;
  
  param_24 = param_24 + -4;
  param_23 = param_23 + -4;
  param_22 = param_22 + -8;
  param_21 = param_21 + -8;
  param_20 = param_20 + -8;
  param_19 = param_19 + -4;
  param_18 = param_18 + -4;
  param_17 = param_17 + -4;
  param_11 = param_11 + -4;
  if (*param_10 < *(int *)(*param_1 * 4 + param_11 + 4) + -1) {
    *param_25 = *param_1 * 4 + 1;
  }
  else if (*param_16 < *(int *)(*param_1 * 4 + param_17 + 4) + -1) {
    *param_25 = *param_1 * 7 + 1;
  }
  else {
    for (nnfc_::k = 1; nnfc_::k <= *param_1; nnfc_::k = nnfc_::k + 1) {
      *(undefined4 *)(nnfc_::k * 4 + param_23) = *(undefined4 *)(nnfc_::k * 4 + param_11);
      *(undefined4 *)(nnfc_::k * 4 + param_24) = 0;
    }
    for (nnfc_::k = 1; nnfc_::k <= *param_1; nnfc_::k = nnfc_::k + 1) {
      *(undefined8 *)(nnfc_::k * 8 + param_21) = 0;
      nnfc_::i1 = 0;
      if (*(int *)(nnfc_::k * 4 + param_24) != 0) {
        nnfc_::i = *(int *)(nnfc_::k * 4 + param_24);
        do {
          nnfc_::i2 = *(int *)(nnfc_::i * 4 + param_24);
          *(int *)(nnfc_::i * 4 + param_24) = nnfc_::i1;
          nnfc_::i1 = nnfc_::i;
          *(undefined8 *)(nnfc_::i * 8 + param_21) = 0;
          nnfc_::i = nnfc_::i2;
        } while (nnfc_::i2 != 0);
      }
      nnfc_::j = *(int *)(nnfc_::k * 4 + param_19);
      nnfc_::jmax = ((*(int *)(nnfc_::k * 4 + param_17 + 4) + nnfc_::j) -
                    *(int *)(nnfc_::k * 4 + param_17)) + -1;
      if (nnfc_::j <= nnfc_::jmax) {
        for (; nnfc_::j <= nnfc_::jmax; nnfc_::j = nnfc_::j + 1) {
          if ((-300 < *(int *)(nnfc_::j * 4 + param_18)) &&
             (*(int *)(nnfc_::j * 4 + param_18) < 300)) {
            *(undefined8 *)(*(int *)(nnfc_::j * 4 + param_18) * 8 + param_21) = 0;
          }
        }
      }
      nnfc_::rk = *(int *)(nnfc_::k * 4 + param_2 + -4);
      nnfc_::jmax = *(int *)(nnfc_::rk * 4 + param_5 + -4 + 4) + -1;
      nnfc_::j = *(int *)(nnfc_::rk * 4 + param_5 + -4);
      nnfc_::jmin = nnfc_::j;
      for (; nnfc_::j <= nnfc_::jmax; nnfc_::j = nnfc_::j + 1) {
        *(undefined8 *)
         (*(int *)(*(int *)(nnfc_::j * 4 + param_6 + -4) * 4 + param_4 + -4) * 8 + param_21) =
             *(undefined8 *)(nnfc_::j * 8 + param_7 + -8);
      }
      _sum = *(double *)(nnfc_::rk * 8 + param_9 + -8);
      for (nnfc_::i = nnfc_::i1; nnfc_::i != 0; nnfc_::i = *(int *)(nnfc_::i * 4 + param_24)) {
        _lki = -*(double *)(nnfc_::i * 8 + param_21);
        *(double *)(*(int *)(nnfc_::i * 4 + param_23) * 8 + param_14 + -8) = -_lki;
        _sum = _sum + *(double *)(nnfc_::i * 8 + param_22) * _lki;
        nnfc_::jmin = *(int *)(nnfc_::i * 4 + param_17);
        nnfc_::jmax = *(int *)(nnfc_::i * 4 + param_17 + 4) + -1;
        if (nnfc_::jmin <= nnfc_::jmax) {
          _mu = *(int *)(nnfc_::i * 4 + param_19) - nnfc_::jmin;
          for (nnfc_::j = nnfc_::jmin; nnfc_::j <= nnfc_::jmax; nnfc_::j = nnfc_::j + 1) {
            *(double *)(*(int *)((nnfc_::j + _mu) * 4 + param_18) * 8 + param_21) =
                 *(double *)(*(int *)((nnfc_::j + _mu) * 4 + param_18) * 8 + param_21) +
                 *(double *)(nnfc_::j * 8 + param_20) * _lki;
          }
        }
      }
      if (*(double *)(nnfc_::k * 8 + param_21) == 0.0) {
        *param_25 = *param_1 * 8 + nnfc_::k;
        return 0;
      }
      _dk = 1.0 / *(double *)(nnfc_::k * 8 + param_21);
      *(double *)(nnfc_::k * 8 + param_15 + -8) = _dk;
      *(double *)(nnfc_::k * 8 + param_22) = _sum * _dk;
      if (*param_1 != nnfc_::k) {
        nnfc_::jmin = *(int *)(nnfc_::k * 4 + param_17);
        nnfc_::jmax = *(int *)(nnfc_::k * 4 + param_17 + 4) + -1;
        if (nnfc_::jmin <= nnfc_::jmax) {
          _mu = *(int *)(nnfc_::k * 4 + param_19) - nnfc_::jmin;
          for (nnfc_::j = nnfc_::jmin; nnfc_::j <= nnfc_::jmax; nnfc_::j = nnfc_::j + 1) {
            if ((-300 < *(int *)((nnfc_::j + _mu) * 4 + param_18)) &&
               (*(int *)((nnfc_::j + _mu) * 4 + param_18) < 300)) {
              *(double *)(nnfc_::j * 8 + param_20) =
                   *(double *)(*(int *)((nnfc_::j + _mu) * 4 + param_18) * 8 + param_21) * _dk;
            }
          }
        }
        nnfc_::i = nnfc_::i1;
        while (nnfc_::i != 0) {
          piVar1 = (int *)(nnfc_::i * 4 + param_23);
          *piVar1 = *piVar1 + 1;
          nnfc_::i1 = *(int *)(nnfc_::i * 4 + param_24);
          if (*(int *)(nnfc_::i * 4 + param_23) < *(int *)(nnfc_::i * 4 + param_11 + 4)) {
            nnfc_::ijlb = (*(int *)(nnfc_::i * 4 + param_23) - *(int *)(nnfc_::i * 4 + param_11)) +
                          *(int *)(nnfc_::i * 4 + param_13 + -4);
            for (nnfc_::j = *(int *)(nnfc_::ijlb * 4 + param_12 + -4);
                nnfc_::i <= *(int *)(nnfc_::j * 4 + param_24);
                nnfc_::j = *(int *)(nnfc_::j * 4 + param_24)) {
            }
            *(undefined4 *)(nnfc_::i * 4 + param_24) = *(undefined4 *)(nnfc_::j * 4 + param_24);
            *(int *)(nnfc_::j * 4 + param_24) = nnfc_::i;
          }
          nnfc_::i = nnfc_::i1;
        }
        nnfc_::i1 = nnfc_::i;
        if (((*(int *)(nnfc_::k * 4 + param_23) < *(int *)(nnfc_::k * 4 + param_11 + 4)) &&
            (nnfc_::j = *(int *)(*(int *)(nnfc_::k * 4 + param_13 + -4) * 4 + param_12 + -4),
            -300 < nnfc_::j)) && (nnfc_::j < 300)) {
          *(undefined4 *)(nnfc_::k * 4 + param_24) = *(undefined4 *)(nnfc_::j * 4 + param_24);
          *(int *)(nnfc_::j * 4 + param_24) = nnfc_::k;
        }
      }
    }
    nnfc_::k = *param_1;
    for (nnfc_::i = 1; nnfc_::i <= *param_1; nnfc_::i = nnfc_::i + 1) {
      _sum = *(double *)(nnfc_::k * 8 + param_22);
      nnfc_::jmin = *(int *)(nnfc_::k * 4 + param_17);
      nnfc_::jmax = *(int *)(nnfc_::k * 4 + param_17 + 4) + -1;
      if (nnfc_::jmin <= nnfc_::jmax) {
        _mu = *(int *)(nnfc_::k * 4 + param_19) - nnfc_::jmin;
        for (nnfc_::j = nnfc_::jmin; nnfc_::j <= nnfc_::jmax; nnfc_::j = nnfc_::j + 1) {
          _sum = _sum - *(double *)(nnfc_::j * 8 + param_20) *
                        *(double *)(*(int *)((nnfc_::j + _mu) * 4 + param_18) * 8 + param_22);
        }
      }
      *(double *)(nnfc_::k * 8 + param_22) = _sum;
      *(double *)(*(int *)(nnfc_::k * 4 + param_3 + -4) * 8 + param_8) = _sum;
      nnfc_::k = nnfc_::k + -1;
    }
    *param_25 = 0;
  }
  return 0;
}

