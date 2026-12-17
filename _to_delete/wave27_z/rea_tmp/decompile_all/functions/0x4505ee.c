// rea decompile_all
// name: lingld
// address: 0x4505ee
// body: available
// range: 0x4505ee-0x451f44 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* lingld */

undefined4 __cdecl
lingld(undefined4 param_1,undefined4 param_2,int param_3,int param_4,int *param_5,int *param_6)

{
  double dVar1;
  
  if (*param_5 == 1) {
    if ((*(double *)(param_3 + 0xaf8) != 0.0) || (NAN(*(double *)(param_3 + 0xaf8)))) {
      *(double *)(param_4 + 8) = *(double *)(param_3 + 0xb00) / *(double *)(param_3 + 0xaf8);
    }
    else {
      *(undefined8 *)(param_4 + 8) = 0;
    }
  }
  else if (((_use_sparse == '\0') || (*param_5 < 10)) || (_nsc == 4)) {
    lingld::n1 = *param_5 + 1;
    lingld::nn1 = *param_5 + -1;
    *param_6 = 0;
    for (lingld::i = 1; lingld::i <= lingld::nn1; lingld::i = lingld::i + 1) {
      lingld::i1 = lingld::i + 1;
      _a = 0.0;
      lingld::l = lingld::i;
      for (lingld::j = lingld::i; lingld::j <= *param_5; lingld::j = lingld::j + 1) {
        _b = 0.0;
        for (lingld::k = lingld::i; lingld::k <= *param_5; lingld::k = lingld::k + 1) {
          if (0.0 <= *(double *)((lingld::j * 0x15e + lingld::k) * 8 + param_3)) {
            if (__mat_min_sq <= *(double *)((lingld::j * 0x15e + lingld::k) * 8 + param_3))
            goto LAB_004507d3;
LAB_004507bc:
            _b = _b + __mat_min;
          }
          else {
            if (-*(double *)((lingld::j * 0x15e + lingld::k) * 8 + param_3) < __mat_min_sq)
            goto LAB_004507bc;
LAB_004507d3:
            if (0.0 <= *(double *)((lingld::j * 0x15e + lingld::k) * 8 + param_3)) {
              dVar1 = *(double *)((lingld::j * 0x15e + lingld::k) * 8 + param_3);
            }
            else {
              dVar1 = -*(double *)((lingld::j * 0x15e + lingld::k) * 8 + param_3);
            }
            if (__mat_max_sq < dVar1) {
              _b = _b + __mat_max;
            }
            else {
              _d1 = *(double *)((lingld::j * 0x15e + lingld::k) * 8 + param_3);
              _b = _b + _d1 * _d1;
            }
          }
        }
        if (_b < __mat_max) {
          if (0.0 <= *(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3)) {
            dVar1 = *(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3);
          }
          else {
            dVar1 = -*(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3);
          }
          if (_b <= dVar1 * __mat_max_sq) {
            if (0.0 <= *(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3)) {
              dVar1 = *(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3);
            }
            else {
              dVar1 = -*(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3);
            }
            if ((__mat_min_sq <= dVar1) &&
               (_c = (*(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3) / _b) *
                     *(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3), _a < _c)) {
              lingld::l = lingld::j;
              _a = _c;
            }
          }
        }
      }
      if (lingld::l != lingld::i) {
        for (lingld::j = lingld::i; lingld::j <= lingld::n1; lingld::j = lingld::j + 1) {
          _c = *(double *)((lingld::i * 0x15e + lingld::j) * 8 + param_3);
          *(undefined8 *)((lingld::i * 0x15e + lingld::j) * 8 + param_3) =
               *(undefined8 *)((lingld::l * 0x15e + lingld::j) * 8 + param_3);
          *(double *)((lingld::l * 0x15e + lingld::j) * 8 + param_3) = _c;
        }
      }
      for (lingld::j = lingld::i1; lingld::j <= *param_5; lingld::j = lingld::j + 1) {
        if (0.0 <= *(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3)) {
          if (*(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3) < __mat_min_sq)
          goto LAB_00450be1;
LAB_00450c43:
          if (0.0 <= *(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3)) {
            if (*(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3) <= 1.0)
            goto LAB_00450cc8;
          }
          else if (-1.0 <= *(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3)) {
LAB_00450cc8:
            if (0.0 <= *(double *)(lingld::i * 0xaf8 + param_3)) {
              dVar1 = *(double *)(lingld::i * 0xaf8 + param_3);
            }
            else {
              dVar1 = -*(double *)(lingld::i * 0xaf8 + param_3);
            }
            if (__mat_max_sq < dVar1) goto LAB_0045150e;
          }
          if (0.0 <= *(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3)) {
            dVar1 = *(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3);
          }
          else {
            dVar1 = -*(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3);
          }
          if (__mat_min <= dVar1) {
            if (*(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3) < 0.0) {
              if (__mat_max_sq < -*(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3))
              goto LAB_00450e48;
LAB_00450eaa:
              if (0.0 <= *(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3)) {
                if (1.0 <= *(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3))
                goto LAB_00450f2f;
              }
              else if (*(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3) <= -1.0) {
LAB_00450f2f:
                if (0.0 <= *(double *)(lingld::i * 0xaf8 + param_3)) {
                  dVar1 = *(double *)(lingld::i * 0xaf8 + param_3);
                }
                else {
                  dVar1 = -*(double *)(lingld::i * 0xaf8 + param_3);
                }
                if (dVar1 < __mat_min_sq) goto LAB_004514e2;
              }
              if (0.0 <= *(double *)(lingld::i * 0xaf8 + param_3)) {
                dVar1 = *(double *)(lingld::i * 0xaf8 + param_3);
              }
              else {
                dVar1 = -*(double *)(lingld::i * 0xaf8 + param_3);
              }
              if (__mat_min <= dVar1) {
                _c = *(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3) /
                     *(double *)(lingld::i * 0xaf8 + param_3);
                for (lingld::k = lingld::i1; lingld::k <= lingld::n1; lingld::k = lingld::k + 1) {
                  if (0.0 <= *(double *)((lingld::i * 0x15e + lingld::k) * 8 + param_3)) {
                    if (*(double *)((lingld::i * 0x15e + lingld::k) * 8 + param_3) < __mat_min_sq)
                    goto LAB_004510dc;
LAB_0045111d:
                    if (0.0 <= *(double *)((lingld::i * 0x15e + lingld::k) * 8 + param_3)) {
                      if (*(double *)((lingld::i * 0x15e + lingld::k) * 8 + param_3) <= 1.0)
                      goto LAB_0045119e;
                    }
                    else if (-1.0 <= *(double *)((lingld::i * 0x15e + lingld::k) * 8 + param_3)) {
LAB_0045119e:
                      dVar1 = _c;
                      if (_c < 0.0) {
                        dVar1 = -_c;
                      }
                      if (dVar1 < __mat_min_sq) goto LAB_004514d7;
                    }
                    if (0.0 <= *(double *)((lingld::i * 0x15e + lingld::k) * 8 + param_3)) {
                      dVar1 = *(double *)((lingld::i * 0x15e + lingld::k) * 8 + param_3);
                    }
                    else {
                      dVar1 = -*(double *)((lingld::i * 0x15e + lingld::k) * 8 + param_3);
                    }
                    if (__mat_min <= dVar1) {
                      dVar1 = _c;
                      if (_c < 0.0) {
                        dVar1 = -_c;
                      }
                      if (__mat_min <= dVar1) {
                        if (*(double *)((lingld::i * 0x15e + lingld::k) * 8 + param_3) < 0.0) {
                          if (__mat_max_sq <
                              -*(double *)((lingld::i * 0x15e + lingld::k) * 8 + param_3))
                          goto LAB_00451346;
LAB_00451387:
                          if (0.0 <= *(double *)((lingld::i * 0x15e + lingld::k) * 8 + param_3)) {
                            if (1.0 <= *(double *)((lingld::i * 0x15e + lingld::k) * 8 + param_3))
                            goto LAB_00451408;
                          }
                          else if (*(double *)((lingld::i * 0x15e + lingld::k) * 8 + param_3) <=
                                   -1.0) {
LAB_00451408:
                            dVar1 = _c;
                            if (_c < 0.0) {
                              dVar1 = -_c;
                            }
                            if (__mat_max_sq < dVar1) goto LAB_004514ab;
                          }
                          *(double *)((lingld::j * 0x15e + lingld::k) * 8 + param_3) =
                               *(double *)((lingld::j * 0x15e + lingld::k) * 8 + param_3) -
                               *(double *)((lingld::i * 0x15e + lingld::k) * 8 + param_3) * _c;
                        }
                        else {
                          if (*(double *)((lingld::i * 0x15e + lingld::k) * 8 + param_3) <=
                              __mat_max_sq) goto LAB_00451387;
LAB_00451346:
                          if (0.0 <= _c) {
                            if (_c < 1.0) goto LAB_00451387;
                          }
                          else if (-1.0 < _c) goto LAB_00451387;
LAB_004514ab:
                          warnga(3,&lingld::a,&lingld::b,&lingld::j,&lingld::k);
                        }
                      }
                    }
                  }
                  else {
                    if (__mat_min_sq <= -*(double *)((lingld::i * 0x15e + lingld::k) * 8 + param_3))
                    goto LAB_0045111d;
LAB_004510dc:
                    if (0.0 <= _c) {
                      if (1.0 < _c) goto LAB_0045111d;
                    }
                    else if (_c < -1.0) goto LAB_0045111d;
                  }
LAB_004514d7:
                }
              }
            }
            else {
              if (*(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3) <= __mat_max_sq)
              goto LAB_00450eaa;
LAB_00450e48:
              if (0.0 <= *(double *)(lingld::i * 0xaf8 + param_3)) {
                if (1.0 < *(double *)(lingld::i * 0xaf8 + param_3)) goto LAB_00450eaa;
              }
              else if (*(double *)(lingld::i * 0xaf8 + param_3) < -1.0) goto LAB_00450eaa;
LAB_004514e2:
              warnga(3,&lingld::a,&lingld::b,&lingld::j,&lingld::i);
            }
          }
        }
        else {
          if (__mat_min_sq <= -*(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3))
          goto LAB_00450c43;
LAB_00450be1:
          if (0.0 <= *(double *)(lingld::i * 0xaf8 + param_3)) {
            if (*(double *)(lingld::i * 0xaf8 + param_3) < 1.0) goto LAB_00450c43;
          }
          else if (-1.0 < *(double *)(lingld::i * 0xaf8 + param_3)) goto LAB_00450c43;
        }
LAB_0045150e:
      }
    }
    for (lingld::l = 1; lingld::l <= *param_5; lingld::l = lingld::l + 1) {
      lingld::i = lingld::n1 - lingld::l;
      lingld::i1 = lingld::i + -1;
      if (0.0 <= *(double *)((lingld::i * 0x15e + lingld::n1) * 8 + param_3)) {
        if (*(double *)((lingld::i * 0x15e + lingld::n1) * 8 + param_3) < __mat_min_sq)
        goto LAB_004515e9;
LAB_0045164b:
        if (0.0 <= *(double *)((lingld::i * 0x15e + lingld::n1) * 8 + param_3)) {
          if (*(double *)((lingld::i * 0x15e + lingld::n1) * 8 + param_3) <= 1.0) goto LAB_004516d0;
        }
        else if (-1.0 <= *(double *)((lingld::i * 0x15e + lingld::n1) * 8 + param_3)) {
LAB_004516d0:
          if (0.0 <= *(double *)(lingld::i * 0xaf8 + param_3)) {
            dVar1 = *(double *)(lingld::i * 0xaf8 + param_3);
          }
          else {
            dVar1 = -*(double *)(lingld::i * 0xaf8 + param_3);
          }
          if (__mat_max_sq < dVar1) goto LAB_00451f14;
        }
        if (0.0 <= *(double *)((lingld::i * 0x15e + lingld::n1) * 8 + param_3)) {
          if (__mat_min <= *(double *)((lingld::i * 0x15e + lingld::n1) * 8 + param_3))
          goto LAB_004517c7;
          goto LAB_00451f14;
        }
        if (-*(double *)((lingld::i * 0x15e + lingld::n1) * 8 + param_3) < __mat_min)
        goto LAB_00451f14;
LAB_004517c7:
        if (0.0 <= *(double *)((lingld::i * 0x15e + lingld::n1) * 8 + param_3)) {
          if (*(double *)((lingld::i * 0x15e + lingld::n1) * 8 + param_3) <= __mat_max_sq)
          goto LAB_004518b2;
LAB_00451850:
          if (0.0 <= *(double *)(lingld::i * 0xaf8 + param_3)) {
            if (1.0 < *(double *)(lingld::i * 0xaf8 + param_3)) goto LAB_004518b2;
          }
          else if (*(double *)(lingld::i * 0xaf8 + param_3) < -1.0) goto LAB_004518b2;
LAB_00451f0f:
          *param_6 = *param_6 + 1;
          goto LAB_00451f14;
        }
        if (__mat_max_sq < -*(double *)((lingld::i * 0x15e + lingld::n1) * 8 + param_3))
        goto LAB_00451850;
LAB_004518b2:
        if (0.0 <= *(double *)((lingld::i * 0x15e + lingld::n1) * 8 + param_3)) {
          if (1.0 <= *(double *)((lingld::i * 0x15e + lingld::n1) * 8 + param_3)) goto LAB_00451937;
        }
        else if (*(double *)((lingld::i * 0x15e + lingld::n1) * 8 + param_3) <= -1.0) {
LAB_00451937:
          if (0.0 <= *(double *)(lingld::i * 0xaf8 + param_3)) {
            dVar1 = *(double *)(lingld::i * 0xaf8 + param_3);
          }
          else {
            dVar1 = -*(double *)(lingld::i * 0xaf8 + param_3);
          }
          if (dVar1 < __mat_min_sq) goto LAB_00451f0f;
        }
        if (0.0 <= *(double *)(lingld::i * 0xaf8 + param_3)) {
          dVar1 = *(double *)(lingld::i * 0xaf8 + param_3);
        }
        else {
          dVar1 = -*(double *)(lingld::i * 0xaf8 + param_3);
        }
        if (dVar1 < __mat_min) goto LAB_00451f0f;
        _c = *(double *)((lingld::i * 0x15e + lingld::n1) * 8 + param_3) /
             *(double *)(lingld::i * 0xaf8 + param_3);
        *(double *)(lingld::i * 8 + param_4) = _c;
        if (lingld::i != 1) {
          for (lingld::j = 1; lingld::j <= lingld::i1; lingld::j = lingld::j + 1) {
            if (0.0 <= *(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3)) {
              if (*(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3) < __mat_min_sq)
              goto LAB_00451b09;
LAB_00451b4a:
              if (0.0 <= *(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3)) {
                if (*(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3) <= 1.0)
                goto LAB_00451bcb;
              }
              else if (-1.0 <= *(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3)) {
LAB_00451bcb:
                dVar1 = _c;
                if (_c < 0.0) {
                  dVar1 = -_c;
                }
                if (dVar1 < __mat_min_sq) goto LAB_00451f04;
              }
              if (0.0 <= *(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3)) {
                dVar1 = *(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3);
              }
              else {
                dVar1 = -*(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3);
              }
              if (__mat_min <= dVar1) {
                dVar1 = _c;
                if (_c < 0.0) {
                  dVar1 = -_c;
                }
                if (__mat_min <= dVar1) {
                  if (*(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3) < 0.0) {
                    if (__mat_max_sq < -*(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3))
                    goto LAB_00451d73;
LAB_00451db4:
                    if (0.0 <= *(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3)) {
                      if (1.0 <= *(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3))
                      goto LAB_00451e35;
                    }
                    else if (*(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3) <= -1.0) {
LAB_00451e35:
                      dVar1 = _c;
                      if (_c < 0.0) {
                        dVar1 = -_c;
                      }
                      if (__mat_max_sq < dVar1) goto LAB_00451ed8;
                    }
                    *(double *)((lingld::j * 0x15e + lingld::n1) * 8 + param_3) =
                         *(double *)((lingld::j * 0x15e + lingld::n1) * 8 + param_3) -
                         *(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3) * _c;
                  }
                  else {
                    if (*(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3) <= __mat_max_sq)
                    goto LAB_00451db4;
LAB_00451d73:
                    if (0.0 <= _c) {
                      if (_c < 1.0) goto LAB_00451db4;
                    }
                    else if (-1.0 < _c) goto LAB_00451db4;
LAB_00451ed8:
                    warnga(3,&lingld::a,&lingld::b,&lingld::j,&lingld::i);
                  }
                }
              }
            }
            else {
              if (__mat_min_sq <= -*(double *)((lingld::j * 0x15e + lingld::i) * 8 + param_3))
              goto LAB_00451b4a;
LAB_00451b09:
              if (0.0 <= _c) {
                if (1.0 < _c) goto LAB_00451b4a;
              }
              else if (_c < -1.0) goto LAB_00451b4a;
            }
LAB_00451f04:
          }
        }
      }
      else {
        if (__mat_min_sq <= -*(double *)((lingld::i * 0x15e + lingld::n1) * 8 + param_3))
        goto LAB_0045164b;
LAB_004515e9:
        if (0.0 <= *(double *)(lingld::i * 0xaf8 + param_3)) {
          if (*(double *)(lingld::i * 0xaf8 + param_3) < 1.0) goto LAB_0045164b;
        }
        else if (-1.0 < *(double *)(lingld::i * 0xaf8 + param_3)) goto LAB_0045164b;
LAB_00451f14:
        *(undefined8 *)(lingld::i * 8 + param_4) = 0;
      }
    }
  }
  else {
    sparse_(param_3,param_4,param_1,param_2,param_5);
    __i_call_lingld = __i_call_lingld + 1;
  }
  return 0;
}

