// rea decompile_all
// name: tmatdp
// address: 0x469dfe
// body: available
// range: 0x469dfe-0x46a8d1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0046a8c6) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* tmatdp */

int __cdecl
tmatdp(int param_1,undefined4 param_2,double *param_3,int param_4,int param_5,int *param_6)

{
  float10 fVar1;
  int local_10;
  
  fVar1 = (float10)log(*param_3);
  _tl = (double)fVar1;
  fVar1 = (float10)power(*param_3,2);
  _tt = (double)fVar1;
  fVar1 = (float10)power(*param_3,3);
  _ttt = (double)fVar1;
  if (param_1 == 0) {
    *(undefined8 *)(param_4 + 0x80) = 0x3ff0000000000000;
    *(double *)(param_4 + 0x88) = -*param_3;
    *(double *)(param_4 + 0x90) = *param_3 * (1.0 - _tl);
    *(double *)(param_4 + 0x98) = _tt / -2.0;
    *(double *)(param_4 + 0xa0) = -0.5 / *param_3;
    *(double *)(param_4 + 0xa8) = _ttt / -6.0;
    *(undefined8 *)(param_4 + 0xf8) = 0x3ff0000000000000;
    *(undefined8 *)(param_4 + 0x100) = 0;
    *(double *)(param_4 + 0x108) = *param_3;
    *(double *)(param_4 + 0x110) = _tt / 2.0;
    *(double *)(param_4 + 0x118) = -1.0 / *param_3;
    *(double *)(param_4 + 0x120) = _ttt / 3.0;
    *(undefined8 *)(param_4 + 0x170) = 0;
    *(undefined8 *)(param_4 + 0x178) = 0xbff0000000000000;
    *(double *)(param_4 + 0x180) = -_tl;
    *(double *)(param_4 + 0x188) = -*param_3;
    *(double *)(param_4 + 400) = 0.5 / _tt;
    *(double *)(param_4 + 0x198) = _tt / -2.0;
    *(undefined8 *)(param_4 + 0x1e8) = 0;
    *(undefined8 *)(param_4 + 0x1f0) = 0;
    *(undefined8 *)(param_4 + 0x1f8) = 0x3ff0000000000000;
    *(double *)(param_4 + 0x200) = *param_3;
    *(double *)(param_4 + 0x208) = 1.0 / _tt;
    *(double *)(param_4 + 0x210) = _tt;
    *(undefined8 *)(param_4 + 0x260) = 0;
    *(undefined8 *)(param_4 + 0x268) = 0;
    *(double *)(param_4 + 0x270) = -1.0 / *param_3;
    *(undefined8 *)(param_4 + 0x278) = 0xbff0000000000000;
    *(double *)(param_4 + 0x280) = -1.0 / _ttt;
    *(double *)(param_4 + 0x288) = -*param_3;
    if (*param_6 < 7) {
      fVar1 = (float10)power(*param_3,4);
      _tttt = (double)fVar1;
      local_10 = (int)ROUND(_tttt);
    }
    else {
      _t7 = _ttt * _tttt;
      _t9 = _t7 * _tt;
      *(double *)(param_4 + 0xb0) = _tttt / -12.0;
      *(double *)(param_4 + 0xb8) = _t7 / -42.0;
      *(double *)(param_4 + 0xc0) = -0.011111111111111112 / _t9;
      *(double *)(param_4 + 0x128) = _tttt / 4.0;
      *(double *)(param_4 + 0x130) = _t7 / 7.0;
      *(double *)(param_4 + 0x138) = -0.1111111111111111 / _t9;
      *(double *)(param_4 + 0x1a0) = _ttt / -3.0;
      *(double *)(param_4 + 0x1a8) = (-_t7 / *param_3) / 6.0;
      *(double *)(param_4 + 0x1b0) = (0.1 / _t9) / *param_3;
      *(double *)(param_4 + 0x218) = _ttt;
      *(double *)(param_4 + 0x220) = _tttt * _tt;
      *(double *)(param_4 + 0x228) = (1.0 / _t9) / *param_3;
      *(double *)(param_4 + 0x290) = -_tt;
      *(double *)(param_4 + 0x298) = -_ttt * _tt;
      *(double *)(param_4 + 0x2a0) = (-1.0 / _t9) / _tt;
      if (*param_6 < 10) {
        tmatdp::j = *param_6 + -9;
        local_10 = tmatdp::j;
      }
      else {
        for (tmatdp::i = 1; tmatdp::i <= tmatdp::j; tmatdp::i = tmatdp::i + 1) {
          tmatdp::m = *(int *)(tmatdp::i * 4 + param_5);
          fVar1 = (float10)power(*param_3,tmatdp::m + -1);
          _tt = (double)fVar1;
          _ttt = *param_3 * _tt;
          *(double *)(tmatdp::i * 8 + param_4 + 0xc0) =
               (-_ttt / (double)tmatdp::m) / (double)(tmatdp::m + -1);
          *(double *)(tmatdp::i * 8 + param_4 + 0x138) = _ttt / (double)tmatdp::m;
          *(double *)(tmatdp::i * 8 + param_4 + 0x1b0) = -_tt / (double)(tmatdp::m + -1);
          *(double *)(tmatdp::i * 8 + param_4 + 0x228) = _tt;
          *(double *)(tmatdp::i * 8 + param_4 + 0x2a0) = -_tt / *param_3;
        }
        local_10 = 0;
      }
    }
  }
  else {
    *(undefined8 *)(param_4 + 0x80) = 0x3ff0000000000000;
    *(double *)(param_4 + 0x88) = *param_3;
    *(double *)(param_4 + 0x90) = *param_3 * _tl;
    *(double *)(param_4 + 0x98) = _tt;
    *(double *)(param_4 + 0xa0) = 1.0 / *param_3;
    *(double *)(param_4 + 0xa8) = _ttt;
    *(undefined8 *)(param_4 + 0xf8) = 0x3ff0000000000000;
    *(undefined8 *)(param_4 + 0x100) = 0;
    *(double *)(param_4 + 0x108) = -*param_3;
    *(double *)(param_4 + 0x110) = -_tt;
    *(double *)(param_4 + 0x118) = 2.0 / *param_3;
    *(double *)(param_4 + 0x120) = _ttt * -2.0;
    *(undefined8 *)(param_4 + 0x170) = 0;
    *(undefined8 *)(param_4 + 0x178) = 0x3ff0000000000000;
    *(double *)(param_4 + 0x180) = _tl + 1.0;
    *(double *)(param_4 + 0x188) = *param_3 + *param_3;
    *(double *)(param_4 + 400) = -1.0 / _tt;
    *(double *)(param_4 + 0x198) = _tt * 3.0;
    *(undefined8 *)(param_4 + 0x1e8) = 0;
    *(undefined8 *)(param_4 + 0x1f0) = 0;
    *(undefined8 *)(param_4 + 0x1f8) = 0xbff0000000000000;
    *(double *)(param_4 + 0x200) = *param_3 * -2.0;
    *(double *)(param_4 + 0x208) = -2.0 / _tt;
    *(double *)(param_4 + 0x210) = _tt * -6.0;
    *(undefined8 *)(param_4 + 0x260) = 0;
    *(undefined8 *)(param_4 + 0x268) = 0;
    *(double *)(param_4 + 0x270) = 1.0 / *param_3;
    *(undefined8 *)(param_4 + 0x278) = 0x4000000000000000;
    *(double *)(param_4 + 0x280) = 2.0 / _ttt;
    *(double *)(param_4 + 0x288) = *param_3 * 6.0;
    if (*param_6 < 7) {
      local_10 = 0;
    }
    else {
      fVar1 = (float10)power(*param_3,4);
      _tttt = (double)fVar1;
      _t7 = _ttt * _tttt;
      _t9 = _t7 * _tt;
      *(double *)(param_4 + 0xb0) = _tttt;
      *(double *)(param_4 + 0xb8) = _t7;
      *(double *)(param_4 + 0xc0) = 1.0 / _t9;
      *(double *)(param_4 + 0x128) = _tttt * -3.0;
      *(double *)(param_4 + 0x130) = _t7 * -6.0;
      *(double *)(param_4 + 0x138) = 10.0 / _t9;
      *(double *)(param_4 + 0x1a0) = _ttt * 4.0;
      *(double *)(param_4 + 0x1a8) = _ttt * _ttt * 7.0;
      *(double *)(param_4 + 0x1b0) = (-9.0 / _t9) / *param_3;
      *(double *)(param_4 + 0x218) = _ttt * -12.0;
      *(double *)(param_4 + 0x220) = -_ttt * _ttt * 42.0;
      *(double *)(param_4 + 0x228) = (-90.0 / _t9) / *param_3;
      *(double *)(param_4 + 0x290) = _tt * 12.0;
      *(double *)(param_4 + 0x298) = _ttt * _tt * 42.0;
      *(double *)(param_4 + 0x2a0) = (90.0 / _t9) / _tt;
      if (*param_6 < 10) {
        local_10 = 0;
      }
      else {
        tmatdp::j = *param_6 + -9;
        for (tmatdp::i = 1; tmatdp::i <= tmatdp::j; tmatdp::i = tmatdp::i + 1) {
          tmatdp::m = *(int *)(tmatdp::i * 4 + param_5);
          fVar1 = (float10)power(*param_3,tmatdp::m + -1);
          _tt = (double)fVar1;
          _ttt = *param_3 * _tt;
          *(double *)(tmatdp::i * 8 + param_4 + 0xc0) = _ttt;
          *(double *)(tmatdp::i * 8 + param_4 + 0x138) = (double)(tmatdp::m + -1) * -_ttt;
          *(double *)(tmatdp::i * 8 + param_4 + 0x1b0) = (double)tmatdp::m * _tt;
          *(double *)(tmatdp::i * 8 + param_4 + 0x228) =
               (double)(tmatdp::m + -1) * (double)tmatdp::m * -_tt;
          *(double *)(tmatdp::i * 8 + param_4 + 0x2a0) =
               ((double)(tmatdp::m + -1) * (double)tmatdp::m * _tt) / *param_3;
        }
        local_10 = 0;
      }
    }
  }
  return local_10;
}

