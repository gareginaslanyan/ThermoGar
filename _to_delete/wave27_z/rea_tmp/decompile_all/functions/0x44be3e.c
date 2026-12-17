// rea decompile_all
// name: hsdop
// address: 0x44be3e
// body: available
// range: 0x44be3e-0x44cf73 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* hsdop */

undefined4 __cdecl
hsdop(int param_1,int param_2,int *param_3,int *param_4,int *param_5,int param_6,int param_7,
     int param_8)

{
  double dVar1;
  float10 fVar2;
  double local_1c;
  
  hsdop::kpha = *(int *)(&_jpha + *param_3 * 4);
  hsdop::isp0 = *param_4 - *param_5;
  hsdop::ip1 = *(int *)(&DAT_00530bb0 + hsdop::kpha * 0x28);
  hsdop::ip2 = hsdop::ip1 + *(int *)(&DAT_00530bac + hsdop::kpha * 0x28) + -1;
  if (hsdop::ip1 <= hsdop::ip2) {
    for (hsdop::n = hsdop::ip1; hsdop::n <= hsdop::ip2; hsdop::n = hsdop::n + 1) {
      hsdop::ipol = 0;
      for (hsdop::m = 1; hsdop::m < 0x1e; hsdop::m = hsdop::m + 2) {
        if (*(int *)(&_istch + (hsdop::n * 0x1f + hsdop::m) * 4) != 0) {
          hsdop::ipol = hsdop::ipol + 1;
          *(undefined4 *)(&hsdop::ipow + hsdop::ipol * 4) =
               *(undefined4 *)(&DAT_00ffe6c4 + (hsdop::n * 0x1f + hsdop::m) * 4);
          *(undefined4 *)(&hsdop::ipel + hsdop::ipol * 4) =
               *(undefined4 *)(*(int *)(&_istch + (hsdop::n * 0x1f + hsdop::m) * 4) * 4 + param_6);
          *(int *)(&hsdop::ippl + hsdop::ipol * 4) =
               *(int *)(*(int *)(&_istch + (hsdop::n * 0x1f + hsdop::m) * 4) * 4 + param_6) -
               hsdop::isp0;
          if (*(int *)(*(int *)(&hsdop::ippl + hsdop::ipol * 4) * 4 + param_7) == 0)
          goto LAB_0044c4ed;
        }
      }
      _vv = 1.0;
      hsdop::m = 2;
      hsdop::m1 = 1;
      hsdop::mp = 0;
LAB_0044c007:
      do {
        if (*(int *)(&DAT_00b2ad88 + *(int *)(&hsdop::ipel + hsdop::m1 * 4) * 0x10) ==
            *(int *)(&DAT_00b2ad88 + *(int *)(&hsdop::ipel + hsdop::m * 4) * 0x10)) {
          hsdop::m = hsdop::m + 1;
          if (hsdop::m <= hsdop::ipol) goto LAB_0044c007;
        }
        do {
          hsdop::m2 = hsdop::m + -1;
          hsdop::k = 0;
          hsdop::mp = hsdop::mp + 1;
          for (hsdop::m = hsdop::m1; hsdop::m <= hsdop::m2; hsdop::m = hsdop::m + 1) {
            hsdop::k = hsdop::k + 1;
            *(undefined8 *)(&hsdop::x + hsdop::k * 8) =
                 *(undefined8 *)(*(int *)(&hsdop::ippl + hsdop::m * 4) * 8 + param_8);
            *(undefined4 *)(&hsdop::ippw + hsdop::k * 4) =
                 *(undefined4 *)(&hsdop::ipow + hsdop::m * 4);
          }
          polyfu(&hsdop::x,&hsdop::ippw,&hsdop::k,&hsdop::fu,&hsdop::dfdx,&hsdop::d2fdx2);
          _vv = _vv * _fu;
          *(double *)(&hsdop::v + hsdop::mp * 8) = _fu;
          hsdop::m0 = hsdop::m1 + -1;
          for (hsdop::j1 = 1; hsdop::j1 <= *param_5; hsdop::j1 = hsdop::j1 + 1) {
            *(undefined8 *)(&hsdop::v1 + (hsdop::mp * 0x5a + hsdop::j1) * 8) = 0;
            for (hsdop::i1 = 1; hsdop::i1 <= hsdop::k; hsdop::i1 = hsdop::i1 + 1) {
              *(double *)(&hsdop::v1 + (hsdop::mp * 0x5a + hsdop::j1) * 8) =
                   *(double *)(&hsdop::v1 + (hsdop::mp * 0x5a + hsdop::j1) * 8) +
                   *(double *)(&hsdop::dfdx + hsdop::i1 * 8) *
                   *(double *)
                    ((*(int *)(*(int *)(&hsdop::ippl + (hsdop::m0 + hsdop::i1) * 4) * 4 + param_7) *
                      0x5b + hsdop::j1) * 8 + param_8);
            }
          }
          hsdop::m1 = hsdop::m2 + 1;
          hsdop::m = hsdop::m2 + 2;
        } while (hsdop::m1 == hsdop::ipol);
      } while (hsdop::m1 < hsdop::ipol);
      for (hsdop::j1 = 1; hsdop::j1 <= *param_5; hsdop::j1 = hsdop::j1 + 1) {
        *(undefined8 *)(&hsdop::vv1 + hsdop::j1 * 8) = 0;
        for (hsdop::i1 = 1; hsdop::i1 <= hsdop::mp; hsdop::i1 = hsdop::i1 + 1) {
          _vh = 1.0;
          for (hsdop::i2 = 1; hsdop::i2 <= hsdop::mp; hsdop::i2 = hsdop::i2 + 1) {
            if (hsdop::i1 == hsdop::i2) {
              dVar1 = *(double *)(&hsdop::v1 + (hsdop::i1 * 0x5a + hsdop::j1) * 8);
            }
            else {
              dVar1 = *(double *)(&hsdop::v + hsdop::i2 * 8);
            }
            _vh = _vh * dVar1;
          }
          *(double *)(&hsdop::vv1 + hsdop::j1 * 8) = *(double *)(&hsdop::vv1 + hsdop::j1 * 8) + _vh;
        }
      }
      _hh = 0.0;
      _ss = 0.0;
      _ht = 0.0;
      for (hsdop::m = 1; hsdop::m <= _nt; hsdop::m = hsdop::m + 1) {
        _hh = _hh + *(double *)(&_coeff + (hsdop::n * 7 + hsdop::m) * 8) *
                    *(double *)(hsdop::m * 8 + 0xb2ab90);
        _ss = _ss - *(double *)(&_coeff + (hsdop::n * 7 + hsdop::m) * 8) *
                    *(double *)(hsdop::m * 8 + 0xb2ac08);
        _ht = _ht + *(double *)(&_coeff + (hsdop::n * 7 + hsdop::m) * 8) *
                    *(double *)(hsdop::m * 8 + 0xb2ac80);
      }
      *(double *)(&_hi + *param_3 * 8) = *(double *)(&_hi + *param_3 * 8) - _vv * _hh;
      *(double *)(&_si + *param_3 * 8) = *(double *)(&_si + *param_3 * 8) - _vv * _ss;
      *(double *)(*param_3 * 8 + param_1) = *(double *)(*param_3 * 8 + param_1) - _vv * _ht;
      for (hsdop::m1 = 1; hsdop::m1 <= *param_5; hsdop::m1 = hsdop::m1 + 1) {
        *(double *)(*(int *)(hsdop::m1 * 4 + param_6) * 8 + param_2) =
             *(double *)(*(int *)(hsdop::m1 * 4 + param_6) * 8 + param_2) -
             *(double *)(&hsdop::vv1 + hsdop::m1 * 8) * _hh;
      }
LAB_0044c4ed:
    }
  }
  hsdop::kpha = *(int *)(&DAT_00530bbc + hsdop::kpha * 0x28);
  hsdop::k = *(int *)(&DAT_00530ba8 + hsdop::kpha * 0x28);
  hsdop::l1 = *(int *)(&DAT_0053ee68 + hsdop::k * 0x1c) + -1;
  for (hsdop::l = 1; hsdop::l <= *(int *)(&DAT_0053ee64 + hsdop::k * 0x1c); hsdop::l = hsdop::l + 1)
  {
    *(undefined4 *)(&hsdop::icomp + hsdop::l * 4) = 0;
    *(undefined8 *)(&hsdop::caux + hsdop::l * 8) = 0;
    for (hsdop::m1 = 1; hsdop::m1 <= _nc_db; hsdop::m1 = hsdop::m1 + 1) {
      if (*(int *)(&_istch + ((hsdop::l + hsdop::l1) * 0x1f + hsdop::m1) * 4) != 0) {
        for (hsdop::m2 = 1; hsdop::m2 <= _ncomp; hsdop::m2 = hsdop::m2 + 1) {
          if (*(int *)(&_jcomp + hsdop::m2 * 4) == hsdop::m1) {
            *(undefined4 *)(&hsdop::icomp + hsdop::l * 4) = *(undefined4 *)(&_jcomp + hsdop::m2 * 4)
            ;
            *(undefined8 *)(&hsdop::caux + hsdop::l * 8) =
                 *(undefined8 *)(*(int *)(&hsdop::icomp + hsdop::l * 4) * 0x2d8 + param_8);
          }
        }
      }
    }
  }
  hsdop::ifmg = *(int *)(&DAT_00530bb4 + hsdop::kpha * 0x28);
  if (hsdop::ifmg != 0) {
    tmagdo(&hsdop::kpha,&hsdop::isp0,&hsdop::b0,&hsdop::tc,&hsdop::tao,&hsdop::gtao,&hsdop::dgdtao,
           &hsdop::d2gtao,&hsdop::af,&hsdop::caux);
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
      _fm = _rlnb * _gtao * __t;
      _DAT_01979108 = -_rlnb * _dgdtao * _tao * __t;
      _DAT_01979110 = _rlnb * _gdgt;
      _DAT_01979118 = (_d2gtao * _tao + _dgdtao + _dgdtao) * -_rlnb * _tao;
      _DAT_01979120 = -_DAT_01979118 / __t;
      _DAT_0197e880 = _tao * _tao * -_rlnb * _dgdtao;
      _DAT_0197e888 = _rdvb * _gtao * __t;
      _d1 = _tao;
      _DAT_0197e898 = _tao * _tao * (_d2gtao * _tao + _dgdtao) * _rlnb;
      _DAT_0197e8a0 = -_rdvb * _dgdtao * _tao * __t;
      _DAT_0197e8b0 = -_DAT_01979120 * _tao;
      _DAT_0197e8b8 = _rdvb * _gdgt;
      *(double *)(&_hi + *param_3 * 8) = *(double *)(&_hi + *param_3 * 8) + _DAT_01979108;
      *(double *)(&_si + *param_3 * 8) = *(double *)(&_si + *param_3 * 8) - _DAT_01979110;
      *(double *)(*param_3 * 8 + param_1) = *(double *)(*param_3 * 8 + param_1) + _DAT_01979118;
      hsdop::l = *(int *)(&DAT_0053ee68 + hsdop::k * 0x1c);
      hsdop::l2 = hsdop::l + *(int *)(&DAT_0053ee64 + hsdop::k * 0x1c) + -1;
      hsdop::l1 = hsdop::l;
      for (; hsdop::l <= hsdop::l2; hsdop::l = hsdop::l + 1) {
        hsdop::m2 = (&DAT_01978884)[hsdop::l - hsdop::l1];
        if (hsdop::m2 != 0) {
          _hh = (_DAT_0197e8a0 * *(double *)(&DAT_00798bf0 + hsdop::l * 0x18) +
                _DAT_0197e898 * *(double *)(&DAT_00798be8 + hsdop::l * 0x18)) * _af *
                *(double *)(&_asubl + hsdop::k * 8);
          for (hsdop::m1 = 1; hsdop::m1 <= *param_5; hsdop::m1 = hsdop::m1 + 1) {
            *(double *)(*(int *)(hsdop::m1 * 4 + param_6) * 8 + param_2) =
                 *(double *)(*(int *)(hsdop::m1 * 4 + param_6) * 8 + param_2) +
                 *(double *)((hsdop::m2 * 0x5b + hsdop::m1) * 8 + param_8) * _hh;
          }
        }
      }
    }
    else {
      hsdop::ifmg = 0;
    }
  }
  hsdop::ip1 = *(int *)(&DAT_0053ee70 + hsdop::k * 0x1c);
  hsdop::ip2 = hsdop::ip1 + *(int *)(&DAT_0053ee6c + hsdop::k * 0x1c) + -1;
  if (hsdop::ip2 <= hsdop::ip1) {
    hsdop::ip1 = *(int *)(&DAT_00530bb0 + hsdop::kpha * 0x28);
    hsdop::ip2 = hsdop::ip1 + *(int *)(&DAT_00530bac + hsdop::kpha * 0x28) + -1;
    if (hsdop::ip2 < hsdop::ip1) {
      return 0;
    }
  }
  hsdop::n = hsdop::ip1;
  do {
    if (hsdop::ip2 < hsdop::n) {
      return 0;
    }
    hsdop::ipol = 0;
    for (hsdop::m = 1; hsdop::m < 8; hsdop::m = hsdop::m + 2) {
      if (*(int *)(&_istch + (hsdop::n * 0x1f + hsdop::m) * 4) != 0) {
        hsdop::ipol = hsdop::ipol + 1;
        *(undefined4 *)(&hsdop::ipow + hsdop::ipol * 4) =
             *(undefined4 *)(&DAT_00ffe6c4 + (hsdop::n * 0x1f + hsdop::m) * 4);
        *(undefined4 *)(&hsdop::ipel + hsdop::ipol * 4) =
             *(undefined4 *)(&_istch + (hsdop::n * 0x1f + hsdop::m) * 4);
        if (*(int *)(&hsdop::icomp + *(int *)(&hsdop::ipel + hsdop::ipol * 4) * 4) == 0)
        goto LAB_0044cf5c;
      }
    }
    for (hsdop::m = 1; hsdop::m <= hsdop::ipol; hsdop::m = hsdop::m + 1) {
      *(undefined8 *)(&hsdop::x + hsdop::m * 8) =
           *(undefined8 *)
            (*(int *)(&hsdop::icomp + *(int *)(&hsdop::ipel + hsdop::m * 4) * 4) * 0x2d8 + param_8);
    }
    polyfu(&hsdop::x,&hsdop::ipow,&hsdop::ipol,&hsdop::fu,&hsdop::dfdx,&hsdop::d2fdx2);
    for (hsdop::j1 = 1; hsdop::j1 <= *param_5; hsdop::j1 = hsdop::j1 + 1) {
      *(undefined8 *)(&hsdop::dfdy + hsdop::j1 * 8) = 0;
      for (hsdop::i1 = 1; hsdop::i1 <= hsdop::ipol; hsdop::i1 = hsdop::i1 + 1) {
        *(double *)(&hsdop::dfdy + hsdop::j1 * 8) =
             *(double *)(&hsdop::dfdy + hsdop::j1 * 8) +
             *(double *)(&hsdop::dfdx + hsdop::i1 * 8) *
             *(double *)
              ((*(int *)(&hsdop::icomp + *(int *)(&hsdop::ipel + hsdop::i1 * 4) * 4) * 0x5b +
               hsdop::j1) * 8 + param_8);
      }
    }
    _hh = 0.0;
    _ss = 0.0;
    _ht = 0.0;
    for (hsdop::m = 1; hsdop::m <= _nt; hsdop::m = hsdop::m + 1) {
      _hh = _hh + *(double *)(&_coeff + (hsdop::n * 7 + hsdop::m) * 8) *
                  *(double *)(hsdop::m * 8 + 0xb2ab90);
      _ss = _ss - *(double *)(&_coeff + (hsdop::n * 7 + hsdop::m) * 8) *
                  *(double *)(hsdop::m * 8 + 0xb2ac08);
      _ht = _ht + *(double *)(&_coeff + (hsdop::n * 7 + hsdop::m) * 8) *
                  *(double *)(hsdop::m * 8 + 0xb2ac80);
    }
    *(double *)(&_hi + *param_3 * 8) = *(double *)(&_hi + *param_3 * 8) + _fu * _hh;
    *(double *)(&_si + *param_3 * 8) = *(double *)(&_si + *param_3 * 8) + _fu * _ss;
    *(double *)(*param_3 * 8 + param_1) = *(double *)(*param_3 * 8 + param_1) + _fu * _ht;
    for (hsdop::m1 = 1; hsdop::m1 <= *param_5; hsdop::m1 = hsdop::m1 + 1) {
      if (0 < hsdop::ifmg) {
        _hh = _hh + (_DAT_0197e8a0 * *(double *)(&DAT_00798bf0 + hsdop::n * 0x18) +
                    _DAT_0197e898 * *(double *)(&DAT_00798be8 + hsdop::n * 0x18)) * _af;
      }
      *(double *)(*(int *)(hsdop::m1 * 4 + param_6) * 8 + param_2) =
           *(double *)(*(int *)(hsdop::m1 * 4 + param_6) * 8 + param_2) +
           *(double *)(&hsdop::dfdy + hsdop::m1 * 8) * _hh;
    }
LAB_0044cf5c:
    hsdop::n = hsdop::n + 1;
  } while( true );
}

