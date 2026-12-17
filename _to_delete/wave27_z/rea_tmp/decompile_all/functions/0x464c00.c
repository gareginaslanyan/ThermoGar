// rea decompile_all
// name: nsfc_
// address: 0x464c00
// body: available
// range: 0x464c00-0x465e9f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* nsfc_ */

undefined4 __cdecl
nsfc_(int *param_1,int param_2,int param_3,int param_4,int param_5,int *param_6,undefined4 *param_7,
     int param_8,int param_9,int *param_10,undefined4 *param_11,int param_12,int param_13,
     int param_14,int param_15,int param_16,int param_17,int param_18,int param_19,int param_20,
     int param_21,int *param_22)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  param_21 = param_21 + -4;
  param_20 = param_20 + -4;
  param_19 = param_19 + -4;
  param_18 = param_18 + -4;
  param_17 = param_17 + -4;
  param_16 = param_16 + -4;
  param_15 = param_15 + -4;
  param_14 = param_14 + -4;
  param_13 = param_13 + -4;
  param_12 = param_12 + -4;
  param_9 = param_9 + -4;
  param_8 = param_8 + -4;
  param_5 = param_5 + -4;
  param_4 = param_4 + -4;
  param_3 = param_3 + -4;
  param_2 = param_2 + -4;
  nsfc_::np1 = *param_1 + 1;
  nsfc_::jlmin = 1;
  nsfc_::jlptr = 0;
  *param_7 = 1;
  nsfc_::jumin = 1;
  nsfc_::juptr = 0;
  *param_11 = 1;
  for (nsfc_::k = 1; nsfc_::k <= *param_1; nsfc_::k = nsfc_::k + 1) {
    *(undefined4 *)(nsfc_::k * 4 + param_17) = 0;
    *(undefined4 *)(nsfc_::k * 4 + param_16) = 0;
    *(undefined4 *)(nsfc_::k * 4 + param_19) = 0;
    *(undefined4 *)(nsfc_::k * 4 + param_21) = 0;
  }
  for (nsfc_::k = 1; nsfc_::k <= *param_1; nsfc_::k = nsfc_::k + 1) {
    nsfc_::rk = *(int *)(nsfc_::k * 4 + param_2);
    nsfc_::iak = *(int *)(nsfc_::rk * 4 + param_4);
    if (*(int *)(nsfc_::rk * 4 + param_4 + 4) <= nsfc_::iak) {
      *param_22 = nsfc_::rk + *param_1;
      return 0;
    }
    nsfc_::jaiak = *(int *)(*(int *)(nsfc_::iak * 4 + param_5) * 4 + param_3);
    iVar3 = nsfc_::i;
    if (nsfc_::k < nsfc_::jaiak) goto LAB_00465e58;
    *(undefined4 *)(nsfc_::k * 4 + param_16) = *(undefined4 *)(nsfc_::jaiak * 4 + param_17);
    *(int *)(nsfc_::jaiak * 4 + param_17) = nsfc_::k;
    *(int *)(nsfc_::k * 4 + param_15) = nsfc_::iak;
  }
  nsfc_::k = 1;
LAB_00464e38:
  if (*param_1 < nsfc_::k) {
    *(int *)(*param_1 * 4 + param_9) = nsfc_::jlptr;
    *(int *)(*param_1 * 4 + param_13) = nsfc_::juptr;
    *param_22 = 0;
  }
  else {
    *(int *)(nsfc_::np1 * 4 + param_14) = nsfc_::np1;
    nsfc_::luk = -1;
    for (nsfc_::vj = *(int *)(nsfc_::k * 4 + param_17); nsfc_::vj != 0;
        nsfc_::vj = *(int *)(nsfc_::vj * 4 + param_16)) {
      iVar3 = nsfc_::np1;
      do {
        nsfc_::qm = iVar3;
        nsfc_::m = nsfc_::qm;
        iVar3 = *(int *)(nsfc_::qm * 4 + param_14);
      } while (iVar3 < nsfc_::vj);
      if (iVar3 == nsfc_::vj) goto LAB_00465e1e;
      nsfc_::luk = nsfc_::luk + 1;
      iVar2 = nsfc_::qm * 4;
      nsfc_::qm = iVar3;
      *(int *)(iVar2 + param_14) = nsfc_::vj;
      *(int *)(nsfc_::vj * 4 + param_14) = nsfc_::qm;
    }
    nsfc_::lastid = 0;
    nsfc_::lasti = 0;
    *(int *)(nsfc_::k * 4 + param_9) = nsfc_::jlptr;
    nsfc_::i = nsfc_::k;
    while (nsfc_::i = *(int *)(nsfc_::i * 4 + param_21), nsfc_::i != 0) {
      nsfc_::qm = nsfc_::np1;
      nsfc_::jmin = *(int *)(nsfc_::i * 4 + param_18);
      nsfc_::jmax = ((*(int *)(nsfc_::i * 4 + param_9) + param_7[nsfc_::i]) - param_7[nsfc_::i + -1]
                    ) + -1;
      nsfc_::length = nsfc_::jmax - nsfc_::jmin;
      if (-1 < nsfc_::length) {
        nsfc_::jtmp = *(int *)(nsfc_::jmin * 4 + param_8);
        if (nsfc_::jtmp == nsfc_::k) {
          *(int *)(nsfc_::i * 4 + param_2) = -*(int *)(nsfc_::i * 4 + param_2);
        }
        else {
          nsfc_::length = nsfc_::length + 1;
        }
        if (nsfc_::lastid < nsfc_::length) {
          nsfc_::lasti = nsfc_::i;
          nsfc_::lastid = nsfc_::length;
        }
        for (nsfc_::j = nsfc_::jmin; nsfc_::j <= nsfc_::jmax; nsfc_::j = nsfc_::j + 1) {
          nsfc_::vj = *(int *)(nsfc_::j * 4 + param_8);
          iVar3 = nsfc_::qm;
          do {
            nsfc_::qm = iVar3;
            nsfc_::m = nsfc_::qm;
            iVar3 = *(int *)(nsfc_::qm * 4 + param_14);
          } while (iVar3 < nsfc_::vj);
          if (iVar3 != nsfc_::vj) {
            nsfc_::luk = nsfc_::luk + 1;
            iVar2 = nsfc_::qm * 4;
            nsfc_::qm = iVar3;
            *(int *)(iVar2 + param_14) = nsfc_::vj;
            *(int *)(nsfc_::vj * 4 + param_14) = nsfc_::qm;
            nsfc_::qm = nsfc_::vj;
            iVar3 = nsfc_::qm;
          }
          nsfc_::qm = iVar3;
        }
      }
    }
    nsfc_::qm = *(int *)(nsfc_::np1 * 4 + param_14);
    iVar3 = 0;
    if (nsfc_::qm == nsfc_::k) {
      if (nsfc_::luk != 0) {
        if (nsfc_::lastid == nsfc_::luk) {
          nsfc_::irll = *(int *)(nsfc_::lasti * 4 + param_18);
          *(int *)(nsfc_::k * 4 + param_9) = nsfc_::irll + 1;
          if (*(int *)(nsfc_::irll * 4 + param_8) != nsfc_::k) {
            piVar1 = (int *)(nsfc_::k * 4 + param_9);
            *piVar1 = *piVar1 + -1;
          }
          goto LAB_004653b4;
        }
        if (nsfc_::jlmin <= nsfc_::jlptr) {
          nsfc_::qm = *(int *)(nsfc_::qm * 4 + param_14);
          for (nsfc_::j = nsfc_::jlmin; nsfc_::j <= nsfc_::jlptr; nsfc_::j = nsfc_::j + 1) {
            if (-1 < *(int *)(nsfc_::j * 4 + param_8) - nsfc_::qm) {
              if (*(int *)(nsfc_::j * 4 + param_8) == nsfc_::qm) {
                *(int *)(nsfc_::k * 4 + param_9) = nsfc_::j;
                nsfc_::i = nsfc_::j;
                goto LAB_0046529e;
              }
              break;
            }
          }
        }
        goto LAB_00465303;
      }
      goto LAB_004653b4;
    }
LAB_00465e58:
    nsfc_::i = iVar3;
    *param_22 = *param_1 * 5 + nsfc_::k;
  }
  return 0;
LAB_0046529e:
  if (nsfc_::jlptr < nsfc_::i) goto LAB_004652f8;
  if (*(int *)(nsfc_::i * 4 + param_8) != nsfc_::qm) goto LAB_00465303;
  nsfc_::qm = *(int *)(nsfc_::qm * 4 + param_14);
  if (*param_1 < nsfc_::qm) goto LAB_004653b4;
  nsfc_::i = nsfc_::i + 1;
  goto LAB_0046529e;
LAB_004652f8:
  nsfc_::jlptr = nsfc_::j + -1;
LAB_00465303:
  nsfc_::jlmin = nsfc_::jlptr + 1;
  *(int *)(nsfc_::k * 4 + param_9) = nsfc_::jlmin;
  if (nsfc_::luk != 0) {
    nsfc_::jlptr = nsfc_::jlptr + nsfc_::luk;
    if (*param_6 < nsfc_::jlptr) {
      *param_22 = *param_1 * 3 + nsfc_::k;
      return 0;
    }
    nsfc_::qm = *(int *)(nsfc_::np1 * 4 + param_14);
    for (nsfc_::j = nsfc_::jlmin; nsfc_::j <= nsfc_::jlptr; nsfc_::j = nsfc_::j + 1) {
      nsfc_::qm = *(int *)(nsfc_::qm * 4 + param_14);
      *(int *)(nsfc_::j * 4 + param_8) = nsfc_::qm;
    }
  }
LAB_004653b4:
  *(undefined4 *)(nsfc_::k * 4 + param_18) = *(undefined4 *)(nsfc_::k * 4 + param_9);
  param_7[nsfc_::k] = nsfc_::luk + param_7[nsfc_::k + -1];
  *(int *)(nsfc_::np1 * 4 + param_14) = nsfc_::np1;
  nsfc_::luk = -1;
  nsfc_::rk = *(int *)(nsfc_::k * 4 + param_2);
  nsfc_::jmin = *(int *)(nsfc_::k * 4 + param_15);
  nsfc_::jmax = *(int *)(nsfc_::rk * 4 + param_4 + 4) + -1;
  if (nsfc_::jmin <= nsfc_::jmax) {
    for (nsfc_::j = nsfc_::jmin; nsfc_::j <= nsfc_::jmax; nsfc_::j = nsfc_::j + 1) {
      nsfc_::vj = *(int *)(*(int *)(nsfc_::j * 4 + param_5) * 4 + param_3);
      nsfc_::qm = nsfc_::np1;
      iVar3 = nsfc_::qm;
      do {
        nsfc_::qm = iVar3;
        nsfc_::m = nsfc_::qm;
        iVar3 = *(int *)(nsfc_::qm * 4 + param_14);
      } while (iVar3 < nsfc_::vj);
      if (iVar3 == nsfc_::vj) {
LAB_00465e1e:
        nsfc_::qm = iVar3;
        *param_22 = *param_1 * 2 + nsfc_::rk;
        return 0;
      }
      nsfc_::luk = nsfc_::luk + 1;
      iVar2 = nsfc_::qm * 4;
      nsfc_::qm = iVar3;
      *(int *)(iVar2 + param_14) = nsfc_::vj;
      *(int *)(nsfc_::vj * 4 + param_14) = nsfc_::qm;
    }
  }
  nsfc_::lastid = 0;
  nsfc_::lasti = 0;
  *(int *)(nsfc_::k * 4 + param_13) = nsfc_::juptr;
  iVar3 = *(int *)(nsfc_::k * 4 + param_19);
  while (nsfc_::i1 = iVar3, nsfc_::i = nsfc_::i1, nsfc_::i1 != 0) {
    iVar3 = *(int *)(nsfc_::i1 * 4 + param_19);
    nsfc_::qm = nsfc_::np1;
    nsfc_::jmin = *(int *)(nsfc_::i1 * 4 + param_20);
    nsfc_::jmax = ((*(int *)(nsfc_::i1 * 4 + param_13) + param_11[nsfc_::i1]) -
                  param_11[nsfc_::i1 + -1]) + -1;
    nsfc_::length = nsfc_::jmax - nsfc_::jmin;
    if (-1 < nsfc_::length) {
      nsfc_::jtmp = *(int *)(nsfc_::jmin * 4 + param_12);
      if (nsfc_::jtmp != nsfc_::k) {
        nsfc_::length = nsfc_::length + 1;
        nsfc_::cend = (*(int *)(nsfc_::i1 * 4 + param_9) + param_7[nsfc_::i1]) -
                      param_7[nsfc_::i1 + -1];
        piVar1 = (int *)(nsfc_::i1 * 4 + param_18);
        nsfc_::i1 = iVar3;
        *piVar1 = *piVar1 + 1;
        iVar3 = nsfc_::i1;
        if (*(int *)(nsfc_::i * 4 + param_18) < nsfc_::cend) {
          nsfc_::j = *(int *)(*(int *)(nsfc_::i * 4 + param_18) * 4 + param_8);
          *(undefined4 *)(nsfc_::i * 4 + param_19) = *(undefined4 *)(nsfc_::j * 4 + param_19);
          *(int *)(nsfc_::j * 4 + param_19) = nsfc_::i;
          iVar3 = nsfc_::i1;
        }
      }
      nsfc_::i1 = iVar3;
      if (nsfc_::lastid < nsfc_::length) {
        nsfc_::lasti = nsfc_::i;
        nsfc_::lastid = nsfc_::length;
      }
      for (nsfc_::j = nsfc_::jmin; iVar3 = nsfc_::i1, nsfc_::j <= nsfc_::jmax;
          nsfc_::j = nsfc_::j + 1) {
        nsfc_::vj = *(int *)(nsfc_::j * 4 + param_12);
        iVar3 = nsfc_::qm;
        do {
          nsfc_::qm = iVar3;
          nsfc_::m = nsfc_::qm;
          iVar3 = *(int *)(nsfc_::qm * 4 + param_14);
        } while (iVar3 < nsfc_::vj);
        if (iVar3 != nsfc_::vj) {
          nsfc_::luk = nsfc_::luk + 1;
          iVar2 = nsfc_::qm * 4;
          nsfc_::qm = iVar3;
          *(int *)(iVar2 + param_14) = nsfc_::vj;
          *(int *)(nsfc_::vj * 4 + param_14) = nsfc_::qm;
          nsfc_::qm = nsfc_::vj;
          iVar3 = nsfc_::qm;
        }
        nsfc_::qm = iVar3;
      }
    }
  }
  if ((int)param_7[nsfc_::k + -1] < (int)param_7[nsfc_::k]) {
    nsfc_::j = *(int *)(*(int *)(nsfc_::k * 4 + param_18) * 4 + param_8);
    *(undefined4 *)(nsfc_::k * 4 + param_19) = *(undefined4 *)(nsfc_::j * 4 + param_19);
    *(int *)(nsfc_::j * 4 + param_19) = nsfc_::k;
  }
  nsfc_::qm = *(int *)(nsfc_::np1 * 4 + param_14);
  iVar3 = nsfc_::i;
  if (nsfc_::qm != nsfc_::k) goto LAB_00465e58;
  if (nsfc_::luk == 0) goto LAB_00465b02;
  if (nsfc_::lastid == nsfc_::luk) {
    nsfc_::irul = *(int *)(nsfc_::lasti * 4 + param_20);
    *(int *)(nsfc_::k * 4 + param_13) = nsfc_::irul + 1;
    if (*(int *)(nsfc_::irul * 4 + param_12) != nsfc_::k) {
      piVar1 = (int *)(nsfc_::k * 4 + param_13);
      *piVar1 = *piVar1 + -1;
    }
    goto LAB_00465b02;
  }
  if (nsfc_::jumin <= nsfc_::juptr) {
    nsfc_::qm = *(int *)(nsfc_::qm * 4 + param_14);
    for (nsfc_::j = nsfc_::jumin; nsfc_::j <= nsfc_::juptr; nsfc_::j = nsfc_::j + 1) {
      if (-1 < *(int *)(nsfc_::j * 4 + param_12) - nsfc_::qm) {
        if (*(int *)(nsfc_::j * 4 + param_12) == nsfc_::qm) {
          *(int *)(nsfc_::k * 4 + param_13) = nsfc_::j;
          nsfc_::i = nsfc_::j;
          goto LAB_004659ec;
        }
        break;
      }
    }
  }
LAB_00465a51:
  nsfc_::jumin = nsfc_::juptr + 1;
  *(int *)(nsfc_::k * 4 + param_13) = nsfc_::jumin;
  if (nsfc_::luk != 0) {
    nsfc_::juptr = nsfc_::juptr + nsfc_::luk;
    if (*param_10 < nsfc_::juptr) {
      *param_22 = *param_1 * 6 + nsfc_::k;
      return 0;
    }
    nsfc_::qm = *(int *)(nsfc_::np1 * 4 + param_14);
    for (nsfc_::j = nsfc_::jumin; nsfc_::j <= nsfc_::juptr; nsfc_::j = nsfc_::j + 1) {
      nsfc_::qm = *(int *)(nsfc_::qm * 4 + param_14);
      *(int *)(nsfc_::j * 4 + param_12) = nsfc_::qm;
    }
  }
LAB_00465b02:
  *(undefined4 *)(nsfc_::k * 4 + param_20) = *(undefined4 *)(nsfc_::k * 4 + param_13);
  param_11[nsfc_::k] = nsfc_::luk + param_11[nsfc_::k + -1];
  nsfc_::i = nsfc_::k;
  while( true ) {
    nsfc_::i1 = *(int *)(nsfc_::i * 4 + param_21);
    if (*(int *)(nsfc_::i * 4 + param_2) < 0) {
      *(int *)(nsfc_::i * 4 + param_2) = -*(int *)(nsfc_::i * 4 + param_2);
    }
    else {
      nsfc_::rend = (*(int *)(nsfc_::i * 4 + param_13) + param_11[nsfc_::i]) -
                    param_11[nsfc_::i + -1];
      if (*(int *)(nsfc_::i * 4 + param_20) < nsfc_::rend) {
        nsfc_::j = *(int *)(*(int *)(nsfc_::i * 4 + param_20) * 4 + param_12);
        *(undefined4 *)(nsfc_::i * 4 + param_21) = *(undefined4 *)(nsfc_::j * 4 + param_21);
        *(int *)(nsfc_::j * 4 + param_21) = nsfc_::i;
      }
    }
    nsfc_::i = nsfc_::i1;
    if (nsfc_::i1 == 0) break;
    piVar1 = (int *)(nsfc_::i1 * 4 + param_20);
    *piVar1 = *piVar1 + 1;
  }
  nsfc_::i = *(int *)(nsfc_::k * 4 + param_17);
  if (nsfc_::i == 0) {
    nsfc_::i = 0;
  }
  else {
    do {
      nsfc_::i1 = *(int *)(nsfc_::i * 4 + param_16);
      piVar1 = (int *)(nsfc_::i * 4 + param_15);
      *piVar1 = *piVar1 + 1;
      if (*(int *)(nsfc_::i * 4 + param_15) <
          *(int *)(*(int *)(nsfc_::i * 4 + param_2) * 4 + param_4 + 4)) {
        nsfc_::irai = *(int *)(nsfc_::i * 4 + param_15);
        nsfc_::jairai = *(int *)(*(int *)(nsfc_::irai * 4 + param_5) * 4 + param_3);
        if (nsfc_::jairai <= nsfc_::i) {
          *(undefined4 *)(nsfc_::i * 4 + param_16) = *(undefined4 *)(nsfc_::jairai * 4 + param_17);
          *(int *)(nsfc_::jairai * 4 + param_17) = nsfc_::i;
        }
      }
      nsfc_::i = nsfc_::i1;
    } while (nsfc_::i1 != 0);
  }
  nsfc_::k = nsfc_::k + 1;
  goto LAB_00464e38;
LAB_004659ec:
  if (nsfc_::juptr < nsfc_::i) goto LAB_00465a46;
  if (*(int *)(nsfc_::i * 4 + param_12) != nsfc_::qm) goto LAB_00465a51;
  nsfc_::qm = *(int *)(nsfc_::qm * 4 + param_14);
  if (*param_1 < nsfc_::qm) goto LAB_00465b02;
  nsfc_::i = nsfc_::i + 1;
  goto LAB_004659ec;
LAB_00465a46:
  nsfc_::juptr = nsfc_::j + -1;
  goto LAB_00465a51;
}

