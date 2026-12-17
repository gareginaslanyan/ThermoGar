// rea decompile_all
// name: disorp
// address: 0x442fee
// body: available
// range: 0x442fee-0x444d5a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* disorp */

undefined4 __cdecl
disorp(int *param_1,int *param_2,int *param_3,int param_4,int param_5,int param_6,int param_7,
      int param_8,int param_9,double *param_10,double *param_11,double *param_12)

{
  double dVar1;
  float10 fVar2;
  double local_1c;
  
  disorp::kpha = *(int *)(&_jpha + *param_1 * 4);
  disorp::isp0 = *param_2 - *param_3;
  _neq1 = _neq + 1;
  disorp::izp1 = *(int *)(&DAT_01524440 + *param_1 * 4);
  disorp::ip1 = *(int *)(&DAT_00530bb0 + disorp::kpha * 0x28);
  disorp::ip2 = disorp::ip1 + *(int *)(&DAT_00530bac + disorp::kpha * 0x28) + -1;
  if (disorp::ip1 <= disorp::ip2) {
    for (disorp::n = disorp::ip1; disorp::n <= disorp::ip2; disorp::n = disorp::n + 1) {
      disorp::ipol = 0;
      for (disorp::m = 1; disorp::m < 0x1e; disorp::m = disorp::m + 2) {
        if (*(int *)(&_istch + (disorp::n * 0x1f + disorp::m) * 4) != 0) {
          disorp::ipol = disorp::ipol + 1;
          *(undefined4 *)(&disorp::ipow + disorp::ipol * 4) =
               *(undefined4 *)(&DAT_00ffe6c4 + (disorp::n * 0x1f + disorp::m) * 4);
          *(undefined4 *)(&disorp::ipel + disorp::ipol * 4) =
               *(undefined4 *)(*(int *)(&_istch + (disorp::n * 0x1f + disorp::m) * 4) * 4 + param_4)
          ;
          *(int *)(&disorp::ippl + disorp::ipol * 4) =
               *(int *)(*(int *)(&_istch + (disorp::n * 0x1f + disorp::m) * 4) * 4 + param_4) -
               disorp::isp0;
          if (*(int *)(*(int *)(&disorp::ippl + disorp::ipol * 4) * 4 + param_5) == 0)
          goto LAB_00443bd9;
        }
      }
      _vv = 1.0;
      disorp::m = 2;
      disorp::m1 = 1;
      disorp::mp = 0;
LAB_004431d3:
      do {
        if (*(int *)(&DAT_00b2ad88 + *(int *)(&disorp::ipel + disorp::m1 * 4) * 0x10) ==
            *(int *)(&DAT_00b2ad88 + *(int *)(&disorp::ipel + disorp::m * 4) * 0x10)) {
          disorp::m = disorp::m + 1;
          if (disorp::m <= disorp::ipol) goto LAB_004431d3;
        }
        do {
          disorp::m2 = disorp::m + -1;
          disorp::k = 0;
          disorp::mp = disorp::mp + 1;
          for (disorp::m = disorp::m1; disorp::m <= disorp::m2; disorp::m = disorp::m + 1) {
            disorp::k = disorp::k + 1;
            *(undefined8 *)(&disorp::x + disorp::k * 8) =
                 *(undefined8 *)(*(int *)(&disorp::ippl + disorp::m * 4) * 8 + param_6);
            *(undefined4 *)(&disorp::ippw + disorp::k * 4) =
                 *(undefined4 *)(&disorp::ipow + disorp::m * 4);
          }
          polyfu(&disorp::x,&disorp::ippw,&disorp::k,&disorp::fu,&disorp::dfdx,&disorp::d2fdx2);
          _vv = _vv * _fu;
          *(double *)(&disorp::v + disorp::mp * 8) = _fu;
          disorp::m0 = disorp::m1 + -1;
          for (disorp::j1 = 1; disorp::j1 <= *param_3; disorp::j1 = disorp::j1 + 1) {
            *(undefined8 *)(&disorp::v1 + (disorp::mp * 0x5a + disorp::j1) * 8) = 0;
            for (disorp::i1 = 1; disorp::i1 <= disorp::k; disorp::i1 = disorp::i1 + 1) {
              *(double *)(&disorp::v1 + (disorp::mp * 0x5a + disorp::j1) * 8) =
                   *(double *)(&disorp::v1 + (disorp::mp * 0x5a + disorp::j1) * 8) +
                   *(double *)(&disorp::dfdx + disorp::i1 * 8) *
                   *(double *)
                    ((*(int *)(*(int *)(&disorp::ippl + (disorp::m0 + disorp::i1) * 4) * 4 + param_5
                              ) * 0x5b + disorp::j1) * 8 + param_6);
            }
            for (disorp::j2 = 1; disorp::j2 <= *param_3; disorp::j2 = disorp::j2 + 1) {
              *(undefined8 *)
               (&disorp::v2 + (disorp::j1 * 0x5a + disorp::mp * 0x1fa4 + disorp::j2) * 8) = 0;
              for (disorp::i1 = 1; disorp::i1 <= disorp::k; disorp::i1 = disorp::i1 + 1) {
                for (disorp::i2 = 1; disorp::i2 <= disorp::k; disorp::i2 = disorp::i2 + 1) {
                  *(double *)
                   (&disorp::v2 + (disorp::j1 * 0x5a + disorp::mp * 0x1fa4 + disorp::j2) * 8) =
                       *(double *)
                        (&disorp::v2 + (disorp::j1 * 0x5a + disorp::mp * 0x1fa4 + disorp::j2) * 8) +
                       *(double *)(&disorp::d2fdx2 + (disorp::i1 * 5 + disorp::i2) * 8) *
                       *(double *)
                        ((*(int *)(*(int *)(&disorp::ippl + (disorp::m0 + disorp::i1) * 4) * 4 +
                                  param_5) * 0x5b + disorp::j1) * 8 + param_6) *
                       *(double *)
                        ((*(int *)(*(int *)(&disorp::ippl + (disorp::m0 + disorp::i2) * 4) * 4 +
                                  param_5) * 0x5b + disorp::j2) * 8 + param_6);
                }
              }
            }
          }
          disorp::m1 = disorp::m2 + 1;
          disorp::m = disorp::m2 + 2;
        } while (disorp::m1 == disorp::ipol);
      } while (disorp::m1 < disorp::ipol);
      for (disorp::j1 = 1; disorp::j1 <= *param_3; disorp::j1 = disorp::j1 + 1) {
        *(undefined8 *)(&disorp::vv1 + disorp::j1 * 8) = 0;
        for (disorp::i1 = 1; disorp::i1 <= disorp::mp; disorp::i1 = disorp::i1 + 1) {
          _vh = 1.0;
          for (disorp::i2 = 1; disorp::i2 <= disorp::mp; disorp::i2 = disorp::i2 + 1) {
            if (disorp::i1 == disorp::i2) {
              dVar1 = *(double *)(&disorp::v1 + (disorp::i1 * 0x5a + disorp::j1) * 8);
            }
            else {
              dVar1 = *(double *)(&disorp::v + disorp::i2 * 8);
            }
            _vh = _vh * dVar1;
          }
          *(double *)(&disorp::vv1 + disorp::j1 * 8) =
               *(double *)(&disorp::vv1 + disorp::j1 * 8) + _vh;
        }
        for (disorp::j2 = 1; disorp::j2 <= *param_3; disorp::j2 = disorp::j2 + 1) {
          *(undefined8 *)(&disorp::vv2 + (disorp::j1 * 0x5a + disorp::j2) * 8) = 0;
          for (disorp::i1 = 1; disorp::i1 <= disorp::mp; disorp::i1 = disorp::i1 + 1) {
            _vh = *(double *)
                   (&disorp::v2 + (disorp::j1 * 0x5a + disorp::i1 * 0x1fa4 + disorp::j2) * 8);
            for (disorp::i2 = 1; disorp::i2 <= disorp::mp; disorp::i2 = disorp::i2 + 1) {
              if (disorp::i1 != disorp::i2) {
                _vh = _vh * *(double *)(&disorp::v + disorp::i2 * 8);
              }
            }
            *(double *)(&disorp::vv2 + (disorp::j1 * 0x5a + disorp::j2) * 8) =
                 *(double *)(&disorp::vv2 + (disorp::j1 * 0x5a + disorp::j2) * 8) + _vh;
            for (disorp::i2 = 1; disorp::i2 <= disorp::mp; disorp::i2 = disorp::i2 + 1) {
              if (disorp::i1 != disorp::i2) {
                _vh = *(double *)(&disorp::v1 + (disorp::i1 * 0x5a + disorp::j1) * 8) *
                      *(double *)(&disorp::v1 + (disorp::i2 * 0x5a + disorp::j2) * 8);
                for (disorp::i3 = 1; disorp::i3 <= disorp::mp; disorp::i3 = disorp::i3 + 1) {
                  if ((disorp::i3 != disorp::i1) && (disorp::i3 != disorp::i2)) {
                    _vh = _vh * *(double *)(&disorp::v + disorp::i3 * 8);
                  }
                }
                *(double *)(&disorp::vv2 + (disorp::j1 * 0x5a + disorp::j2) * 8) =
                     *(double *)(&disorp::vv2 + (disorp::j1 * 0x5a + disorp::j2) * 8) + _vh;
              }
            }
          }
        }
      }
      _g = 0.0;
      _gt = 0.0;
      for (disorp::m = 1; disorp::m <= _nt; disorp::m = disorp::m + 1) {
        _g = _g + *(double *)(&_coeff + (disorp::n * 7 + disorp::m) * 8) *
                  *(double *)(disorp::m * 8 + 0xb2ab18);
        _gt = _gt + *(double *)(&_coeff + (disorp::n * 7 + disorp::m) * 8) *
                    *(double *)(disorp::m * 8 + 0xb2ac08);
      }
      if (disorp::izp1 != 0) {
        *(double *)((disorp::izp1 * 0x15e + _neq1) * 8 + param_7) =
             *(double *)((disorp::izp1 * 0x15e + _neq1) * 8 + param_7) - _vv * _g;
        (&_dt)[disorp::izp1] = (double)(&_dt)[disorp::izp1] - _vv * _gt;
        if (_izut != 0) {
          *(double *)((disorp::izp1 * 0x15e + _izut) * 8 + param_7) =
               *(double *)((disorp::izp1 * 0x15e + _izut) * 8 + param_7) - _vv * _gt;
        }
      }
      for (disorp::m1 = 1; disorp::m1 <= *param_3; disorp::m1 = disorp::m1 + 1) {
        disorp::izc = *(int *)(&_izuc + *(int *)(disorp::m1 * 4 + param_4) * 4);
        if (0 < disorp::izc) {
          *(double *)((disorp::izc * 0x15e + _neq1) * 8 + param_7) =
               *(double *)((disorp::izc * 0x15e + _neq1) * 8 + param_7) -
               *(double *)(&disorp::vv1 + disorp::m1 * 8) * _g;
          (&_dt)[disorp::izc] =
               (double)(&_dt)[disorp::izc] - *(double *)(&disorp::vv1 + disorp::m1 * 8) * _gt;
          if (_izut != 0) {
            *(double *)((disorp::izc * 0x15e + _izut) * 8 + param_7) =
                 *(double *)((disorp::izc * 0x15e + _izut) * 8 + param_7) -
                 *(double *)(&disorp::vv1 + disorp::m1 * 8) * _gt;
          }
          if (disorp::izp1 != 0) {
            *(double *)((disorp::izp1 * 0x15e + disorp::izc) * 8 + param_7) =
                 *(double *)((disorp::izp1 * 0x15e + disorp::izc) * 8 + param_7) -
                 *(double *)(&disorp::vv1 + disorp::m1 * 8) * _g;
          }
          for (disorp::m2 = 1; disorp::m2 <= *param_3; disorp::m2 = disorp::m2 + 1) {
            disorp::izc1 = *(int *)(&_izuc + *(int *)(disorp::m2 * 4 + param_4) * 4);
            if (0 < disorp::izc1) {
              *(double *)((disorp::izc * 0x15e + disorp::izc1) * 8 + param_7) =
                   *(double *)((disorp::izc * 0x15e + disorp::izc1) * 8 + param_7) -
                   *(double *)(&disorp::vv2 + (disorp::m1 * 0x5a + disorp::m2) * 8) * _g;
            }
          }
        }
      }
LAB_00443bd9:
    }
  }
  disorp::kpha = *(int *)(&DAT_00530bbc + disorp::kpha * 0x28);
  disorp::k = *(int *)(&DAT_00530ba8 + disorp::kpha * 0x28);
  disorp::l1 = *(int *)(&DAT_0053ee68 + disorp::k * 0x1c) + -1;
  for (disorp::l = 1; disorp::l <= *(int *)(&DAT_0053ee64 + disorp::k * 0x1c);
      disorp::l = disorp::l + 1) {
    *(undefined4 *)(&disorp::icomp + disorp::l * 4) = 0;
    *(undefined8 *)(&disorp::caux + disorp::l * 8) = 0;
    for (disorp::m1 = 1; disorp::m1 <= _nc_db; disorp::m1 = disorp::m1 + 1) {
      if (*(int *)(&_istch + ((disorp::l + disorp::l1) * 0x1f + disorp::m1) * 4) != 0) {
        for (disorp::m2 = 1; disorp::m2 <= _ncomp; disorp::m2 = disorp::m2 + 1) {
          if (*(int *)(&_jcomp + disorp::m2 * 4) == disorp::m1) {
            *(undefined4 *)(&disorp::icomp + disorp::l * 4) =
                 *(undefined4 *)(&_jcomp + disorp::m2 * 4);
            *(undefined8 *)(&disorp::caux + disorp::l * 8) =
                 *(undefined8 *)(*(int *)(&disorp::icomp + disorp::l * 4) * 0x2d8 + param_6);
          }
        }
      }
    }
  }
  disorp::ifmg = *(int *)(&DAT_00530bb4 + disorp::kpha * 0x28);
  if (disorp::ifmg != 0) {
    tmagdo(&disorp::kpha,&disorp::isp0,&disorp::b0,&disorp::tc,&disorp::tao,&disorp::gtao,
           &disorp::dgdtao,&disorp::d2gtao,&disorp::af,&disorp::caux);
    if ((__mat_min <= _tc) || (_tc <= -__mat_min)) {
      if (0.0 <= _b0) {
        local_1c = _b0 + 1.0;
      }
      else {
        local_1c = 1.0 - _b0;
      }
      _b1 = local_1c;
      fVar2 = (float10)log(local_1c);
      _rlnb = (double)(fVar2 * (float10)8.31451);
      _rdvb = 8.31451 / _b1;
      _gdgt = _dgdtao * _tao + _gtao;
      _d2gdt2 = ((_d2gtao * _tao + _dgdtao + _dgdtao) * _rlnb) / _tc;
      _rbtg = _rdvb * __t * _gtao;
      _d1 = _tao;
      _add = _tao * _tao * -_dgdtao;
      *param_12 = _rdvb * _add;
      _rlbdt = _rlnb * _add;
      *param_10 = -_rbtg / _b1;
      _rlbg2 = -_d2gdt2 * _tao;
      *param_11 = -_rlbg2 * _tao;
      _rbgdg = _rdvb * _gdgt;
      *(double *)((disorp::izp1 * 0x15e + _neq1) * 8 + param_7) =
           *(double *)((disorp::izp1 * 0x15e + _neq1) * 8 + param_7) + _rlnb * __t * _gtao;
      _add = _rlnb * _gdgt;
      (&_dt)[disorp::izp1] = (double)(&_dt)[disorp::izp1] + _add;
      if (_izut != 0) {
        *(double *)((disorp::izp1 * 0x15e + _izut) * 8 + param_7) =
             *(double *)((disorp::izp1 * 0x15e + _izut) * 8 + param_7) + _add;
      }
      disorp::l = *(int *)(&DAT_0053ee68 + disorp::k * 0x1c);
      disorp::l2 = disorp::l + *(int *)(&DAT_0053ee64 + disorp::k * 0x1c) + -1;
      disorp::l1 = disorp::l;
      for (; disorp::l <= disorp::l2; disorp::l = disorp::l + 1) {
        disorp::m2 = (&DAT_0166cb34)[disorp::l - disorp::l1];
        if (disorp::m2 != 0) {
          for (disorp::m1 = 1; disorp::m1 <= *param_3; disorp::m1 = disorp::m1 + 1) {
            disorp::izc = *(int *)(&_izuc + *(int *)(disorp::m1 * 4 + param_4) * 4);
            if (0 < disorp::izc) {
              _add = *(double *)(&_asubl + disorp::k * 8) * _af *
                     *(double *)((disorp::m2 * 0x5b + disorp::m1) * 8 + param_6);
              _gm = (*(double *)(&DAT_00798be8 + disorp::l * 0x18) * _rlbdt +
                    *(double *)(&DAT_00798bf0 + disorp::l * 0x18) * _rbtg) * _add;
              _gtm = (*(double *)(&DAT_00798be8 + disorp::l * 0x18) * _rlbg2 +
                     *(double *)(&DAT_00798bf0 + disorp::l * 0x18) * _rbgdg) * _add;
              *(double *)((disorp::izc * 0x15e + _neq1) * 8 + param_7) =
                   *(double *)((disorp::izc * 0x15e + _neq1) * 8 + param_7) + _gm;
              (&_dt)[disorp::izc] = (double)(&_dt)[disorp::izc] + _gtm;
              if (0 < _izut) {
                *(double *)((disorp::izc * 0x15e + _izut) * 8 + param_7) =
                     *(double *)((disorp::izc * 0x15e + _izut) * 8 + param_7) + _gtm;
              }
              if (0 < disorp::izp1) {
                *(double *)((disorp::izp1 * 0x15e + disorp::izc) * 8 + param_7) =
                     *(double *)((disorp::izp1 * 0x15e + disorp::izc) * 8 + param_7) + _gm;
              }
              *(double *)(disorp::izc * 8 + param_8) =
                   *(double *)(disorp::izc * 8 + param_8) +
                   *(double *)(&DAT_00798bf0 + disorp::l * 0x18) * _add;
              *(double *)(disorp::izc * 8 + param_9) =
                   *(double *)(disorp::izc * 8 + param_9) +
                   *(double *)(&DAT_00798be8 + disorp::l * 0x18) * _add;
            }
          }
        }
      }
    }
    else {
      disorp::ifmg = 0;
    }
  }
  disorp::ip1 = *(int *)(&DAT_0053ee70 + disorp::k * 0x1c);
  disorp::ip2 = disorp::ip1 + *(int *)(&DAT_0053ee6c + disorp::k * 0x1c) + -1;
  if (disorp::ip2 <= disorp::ip1) {
    disorp::ip1 = *(int *)(&DAT_00530bb0 + disorp::kpha * 0x28);
    disorp::ip2 = disorp::ip1 + *(int *)(&DAT_00530bac + disorp::kpha * 0x28) + -1;
    if (disorp::ip2 < disorp::ip1) {
      return 0;
    }
  }
  disorp::n = disorp::ip1;
  do {
    if (disorp::ip2 < disorp::n) {
      return 0;
    }
    disorp::ipol = 0;
    for (disorp::m = 1; disorp::m < 8; disorp::m = disorp::m + 2) {
      if (*(int *)(&_istch + (disorp::n * 0x1f + disorp::m) * 4) != 0) {
        disorp::ipol = disorp::ipol + 1;
        *(undefined4 *)(&disorp::ipow + disorp::ipol * 4) =
             *(undefined4 *)(&DAT_00ffe6c4 + (disorp::n * 0x1f + disorp::m) * 4);
        *(undefined4 *)(&disorp::ipel + disorp::ipol * 4) =
             *(undefined4 *)(&_istch + (disorp::n * 0x1f + disorp::m) * 4);
        if (*(int *)(&disorp::icomp + *(int *)(&disorp::ipel + disorp::ipol * 4) * 4) == 0)
        goto LAB_00444d43;
      }
    }
    for (disorp::m = 1; disorp::m <= disorp::ipol; disorp::m = disorp::m + 1) {
      *(undefined8 *)(&disorp::x + disorp::m * 8) =
           *(undefined8 *)
            (*(int *)(&disorp::icomp + *(int *)(&disorp::ipel + disorp::m * 4) * 4) * 0x2d8 +
            param_6);
    }
    polyfu(&disorp::x,&disorp::ipow,&disorp::ipol,&disorp::fu,&disorp::dfdx,&disorp::d2fdx2);
    for (disorp::j1 = 1; disorp::j1 <= *param_3; disorp::j1 = disorp::j1 + 1) {
      *(undefined8 *)(&disorp::dfdy + disorp::j1 * 8) = 0;
      for (disorp::i1 = 1; disorp::i1 <= disorp::ipol; disorp::i1 = disorp::i1 + 1) {
        *(double *)(&disorp::dfdy + disorp::j1 * 8) =
             *(double *)(&disorp::dfdy + disorp::j1 * 8) +
             *(double *)(&disorp::dfdx + disorp::i1 * 8) *
             *(double *)
              ((*(int *)(&disorp::icomp + *(int *)(&disorp::ipel + disorp::i1 * 4) * 4) * 0x5b +
               disorp::j1) * 8 + param_6);
      }
      for (disorp::j2 = 1; disorp::j2 <= *param_3; disorp::j2 = disorp::j2 + 1) {
        *(undefined8 *)(&disorp::d2fdy2 + (disorp::j1 * 0x5a + disorp::j2) * 8) = 0;
        for (disorp::i1 = 1; disorp::i1 <= disorp::ipol; disorp::i1 = disorp::i1 + 1) {
          for (disorp::i2 = 1; disorp::i2 <= disorp::ipol; disorp::i2 = disorp::i2 + 1) {
            *(double *)(&disorp::d2fdy2 + (disorp::j1 * 0x5a + disorp::j2) * 8) =
                 *(double *)(&disorp::d2fdy2 + (disorp::j1 * 0x5a + disorp::j2) * 8) +
                 *(double *)(&disorp::d2fdx2 + (disorp::i1 * 5 + disorp::i2) * 8) *
                 *(double *)
                  ((*(int *)(&disorp::icomp + *(int *)(&disorp::ipel + disorp::i1 * 4) * 4) * 0x5b +
                   disorp::j1) * 8 + param_6) *
                 *(double *)
                  ((*(int *)(&disorp::icomp + *(int *)(&disorp::ipel + disorp::i2 * 4) * 4) * 0x5b +
                   disorp::j2) * 8 + param_6);
          }
        }
      }
    }
    _g = 0.0;
    _gt = 0.0;
    for (disorp::m = 1; disorp::m <= _nt; disorp::m = disorp::m + 1) {
      _g = _g + *(double *)(&_coeff + (disorp::n * 7 + disorp::m) * 8) *
                *(double *)(disorp::m * 8 + 0xb2ab18);
      _gt = _gt + *(double *)(&_coeff + (disorp::n * 7 + disorp::m) * 8) *
                  *(double *)(disorp::m * 8 + 0xb2ac08);
    }
    if (disorp::izp1 != 0) {
      *(double *)((disorp::izp1 * 0x15e + _neq1) * 8 + param_7) =
           *(double *)((disorp::izp1 * 0x15e + _neq1) * 8 + param_7) + _g * _fu;
      (&_dt)[disorp::izp1] = (double)(&_dt)[disorp::izp1] + _gt * _fu;
      if (0 < _izut) {
        *(double *)((disorp::izp1 * 0x15e + _izut) * 8 + param_7) =
             *(double *)((disorp::izp1 * 0x15e + _izut) * 8 + param_7) + _gt * _fu;
      }
    }
    for (disorp::m1 = 1; disorp::m1 <= *param_3; disorp::m1 = disorp::m1 + 1) {
      disorp::izc = *(int *)(&_izuc + *(int *)(disorp::m1 * 4 + param_4) * 4);
      if (0 < disorp::izc) {
        *(double *)((disorp::izc * 0x15e + _neq1) * 8 + param_7) =
             *(double *)((disorp::izc * 0x15e + _neq1) * 8 + param_7) +
             *(double *)(&disorp::dfdy + disorp::m1 * 8) * _g;
        (&_dt)[disorp::izc] =
             (double)(&_dt)[disorp::izc] + *(double *)(&disorp::dfdy + disorp::m1 * 8) * _gt;
        if (0 < _izut) {
          *(double *)((disorp::izc * 0x15e + _izut) * 8 + param_7) =
               *(double *)((disorp::izc * 0x15e + _izut) * 8 + param_7) +
               *(double *)(&disorp::dfdy + disorp::m1 * 8) * _gt;
        }
        if (0 < disorp::izp1) {
          *(double *)((disorp::izp1 * 0x15e + disorp::izc) * 8 + param_7) =
               *(double *)((disorp::izp1 * 0x15e + disorp::izc) * 8 + param_7) +
               *(double *)(&disorp::dfdy + disorp::m1 * 8) * _g;
        }
        if (disorp::ifmg != 0) {
          _gm = (*(double *)(&DAT_00798be8 + disorp::n * 0x18) * _rlbdt +
                *(double *)(&DAT_00798bf0 + disorp::n * 0x18) * _rbtg) * _af;
          _gtm = (*(double *)(&DAT_00798be8 + disorp::n * 0x18) * _rlbg2 +
                 *(double *)(&DAT_00798bf0 + disorp::n * 0x18) * _rbgdg) * _af;
          *(double *)((disorp::izc * 0x15e + _neq1) * 8 + param_7) =
               *(double *)((disorp::izc * 0x15e + _neq1) * 8 + param_7) +
               *(double *)(&disorp::dfdy + disorp::m1 * 8) * _gm;
          (&_dt)[disorp::izc] =
               (double)(&_dt)[disorp::izc] + *(double *)(&disorp::dfdy + disorp::m1 * 8) * _gtm;
          if (0 < _izut) {
            *(double *)((disorp::izc * 0x15e + _izut) * 8 + param_7) =
                 *(double *)((disorp::izc * 0x15e + _izut) * 8 + param_7) +
                 *(double *)(&disorp::dfdy + disorp::m1 * 8) * _gtm;
          }
          if (0 < disorp::izp1) {
            *(double *)((disorp::izp1 * 0x15e + disorp::izc) * 8 + param_7) =
                 *(double *)((disorp::izp1 * 0x15e + disorp::izc) * 8 + param_7) +
                 *(double *)(&disorp::dfdy + disorp::m1 * 8) * _gm;
          }
          *(double *)(disorp::izc * 8 + param_8) =
               *(double *)(disorp::izc * 8 + param_8) +
               *(double *)(&disorp::dfdy + disorp::m1 * 8) *
               *(double *)(&DAT_00798bf0 + disorp::n * 0x18) * _af;
          *(double *)(disorp::izc * 8 + param_9) =
               *(double *)(disorp::izc * 8 + param_9) +
               *(double *)(&disorp::dfdy + disorp::m1 * 8) *
               *(double *)(&DAT_00798be8 + disorp::n * 0x18) * _af;
        }
        for (disorp::m2 = 1; disorp::m2 <= *param_3; disorp::m2 = disorp::m2 + 1) {
          disorp::izc1 = *(int *)(&_izuc + *(int *)(disorp::m2 * 4 + param_4) * 4);
          if ((0 < disorp::izc1) &&
             (*(double *)((disorp::izc * 0x15e + disorp::izc1) * 8 + param_7) =
                   *(double *)((disorp::izc * 0x15e + disorp::izc1) * 8 + param_7) +
                   *(double *)(&disorp::d2fdy2 + (disorp::m1 * 0x5a + disorp::m2) * 8) * _g,
             0 < disorp::ifmg)) {
            *(double *)((disorp::izc * 0x15e + disorp::izc1) * 8 + param_7) =
                 *(double *)((disorp::izc * 0x15e + disorp::izc1) * 8 + param_7) +
                 *(double *)(&disorp::d2fdy2 + (disorp::m1 * 0x5a + disorp::m2) * 8) * _gm;
          }
        }
      }
    }
LAB_00444d43:
    disorp::n = disorp::n + 1;
  } while( true );
}

