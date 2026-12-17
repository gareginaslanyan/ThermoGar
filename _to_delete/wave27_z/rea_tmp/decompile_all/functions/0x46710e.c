// rea decompile_all
// name: sparce_solver_
// address: 0x46710e
// body: available
// range: 0x46710e-0x4679be inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* sparce_solver_ */

undefined4 __cdecl
sparce_solver_(int *param_1,undefined4 param_2,int param_3,undefined4 param_4,undefined4 param_5,
              undefined4 param_6,undefined4 param_7,undefined4 param_8,undefined4 param_9,
              int *param_10,int param_11,int param_12,int *param_13,int *param_14,int *param_15)

{
  param_12 = param_12 + -8;
  param_11 = param_11 + -4;
  if ((*param_14 < 1) || (5 < *param_14)) {
    *param_15 = *param_1 * 0xb + 1;
    return 0;
  }
  sparce_solver_::il = 1;
  sparce_solver_::ijl = *param_1 + 2;
  sparce_solver_::iu = sparce_solver_::ijl + *param_1;
  sparce_solver_::iju = sparce_solver_::iu + *param_1 + 1;
  sparce_solver_::irl = sparce_solver_::iju + *param_1;
  sparce_solver_::jrl = sparce_solver_::irl + *param_1;
  sparce_solver_::jl = sparce_solver_::jrl + *param_1;
  if ((*param_14 + -5) * (*param_14 + -1) == 0) {
    sparce_solver_::max =
         ((*param_10 * sparce_solver_::lratio - sparce_solver_::jl) - *param_1) + *param_1 * -5;
    sparce_solver_::jlmax = sparce_solver_::max / 2;
    sparce_solver_::q = sparce_solver_::jlmax + sparce_solver_::jl;
    sparce_solver_::ira = sparce_solver_::q + *param_1 + 1;
    sparce_solver_::jra = sparce_solver_::ira + *param_1;
    sparce_solver_::irac = sparce_solver_::jra + *param_1;
    sparce_solver_::iru = sparce_solver_::irac + *param_1;
    sparce_solver_::jru = sparce_solver_::iru + *param_1;
    sparce_solver_::jutmp = sparce_solver_::jru + *param_1;
    sparce_solver_::jumax = (*param_10 * sparce_solver_::lratio - sparce_solver_::jutmp) + 1;
    *param_13 = sparce_solver_::max / sparce_solver_::lratio;
    if ((0 < sparce_solver_::jlmax) && (0 < sparce_solver_::jumax)) {
      for (sparce_solver_::i = 1; sparce_solver_::i <= *param_1;
          sparce_solver_::i = sparce_solver_::i + 1) {
        if (*(int *)(sparce_solver_::i * 4 + param_3 + -4) != sparce_solver_::i) {
          sparce_solver_::ar = (*param_10 - *param_1) + 1;
          nroc_(param_1,param_4,param_5,param_6,param_7,sparce_solver_::il * 4 + param_11,
                sparce_solver_::ar * 8 + param_12,sparce_solver_::iu * 4 + param_11,param_15);
          if (*param_15 != 0) {
            return 0;
          }
          break;
        }
      }
      nsfc_(param_1,param_2,param_4,param_5,param_6,&sparce_solver_::jlmax,
            sparce_solver_::il * 4 + param_11,sparce_solver_::jl * 4 + param_11,
            sparce_solver_::ijl * 4 + param_11,&sparce_solver_::jumax,
            sparce_solver_::iu * 4 + param_11,sparce_solver_::jutmp * 4 + param_11,
            sparce_solver_::iju * 4 + param_11,sparce_solver_::q * 4 + param_11,
            sparce_solver_::ira * 4 + param_11,sparce_solver_::jra * 4 + param_11,
            sparce_solver_::irac * 4 + param_11,sparce_solver_::irl * 4 + param_11,
            sparce_solver_::jrl * 4 + param_11,sparce_solver_::iru * 4 + param_11,
            sparce_solver_::jru * 4 + param_11,param_15);
      if (*param_15 != 0) {
        return 0;
      }
      sparce_solver_::ju =
           *(int *)((sparce_solver_::ijl + *param_1) * 4 + param_11 + -4) + sparce_solver_::jl;
      sparce_solver_::jumax = *(int *)((sparce_solver_::iju + *param_1) * 4 + param_11 + -4);
      if (0 < sparce_solver_::jumax) {
        for (sparce_solver_::j = 1; sparce_solver_::j <= sparce_solver_::jumax;
            sparce_solver_::j = sparce_solver_::j + 1) {
          *(undefined4 *)((sparce_solver_::j + sparce_solver_::ju) * 4 + param_11 + -4) =
               *(undefined4 *)((sparce_solver_::j + sparce_solver_::jutmp) * 4 + param_11 + -4);
        }
      }
      goto LAB_00467567;
    }
LAB_00467980:
    *param_15 = *param_1 * 10 + 1;
  }
  else {
LAB_00467567:
    sparce_solver_::jlmax = *(int *)((sparce_solver_::ijl + *param_1) * 4 + param_11 + -4);
    sparce_solver_::ju = sparce_solver_::jlmax + sparce_solver_::jl;
    sparce_solver_::jumax = *(int *)((sparce_solver_::iju + *param_1) * 4 + param_11 + -4);
    sparce_solver_::l =
         (sparce_solver_::jumax + sparce_solver_::ju + sparce_solver_::lratio + -2) /
         sparce_solver_::lratio + 1;
    sparce_solver_::lmax = *(int *)((sparce_solver_::il + *param_1) * 4 + param_11) + -1;
    sparce_solver_::d = sparce_solver_::lmax + sparce_solver_::l;
    sparce_solver_::u = sparce_solver_::d + *param_1;
    sparce_solver_::row = (*param_10 - *param_1) + 1;
    sparce_solver_::tmp = sparce_solver_::row - *param_1;
    sparce_solver_::umax = sparce_solver_::tmp - sparce_solver_::u;
    *param_13 = (sparce_solver_::umax - *(int *)((sparce_solver_::iu + *param_1) * 4 + param_11)) +
                1;
    if ((*param_14 + -2) * (*param_14 + -1) == 0) {
      if (sparce_solver_::umax < 1) goto LAB_00467980;
      nnfc_(param_1,param_2,param_3,param_4,param_5,param_6,param_7,param_9,param_8,
            &sparce_solver_::lmax,sparce_solver_::il * 4 + param_11,
            sparce_solver_::jl * 4 + param_11,sparce_solver_::ijl * 4 + param_11,
            sparce_solver_::l * 8 + param_12,sparce_solver_::d * 8 + param_12,&sparce_solver_::umax,
            sparce_solver_::iu * 4 + param_11,sparce_solver_::ju * 4 + param_11,
            sparce_solver_::iju * 4 + param_11,sparce_solver_::u * 8 + param_12,
            sparce_solver_::row * 8 + param_12,sparce_solver_::tmp * 8 + param_12,
            sparce_solver_::irl * 4 + param_11,sparce_solver_::jrl * 4 + param_11,param_15);
      if (*param_15 != 0) {
        return 0;
      }
    }
    if (*param_14 == 3) {
      nnsc_(param_1,param_2,param_3,sparce_solver_::il * 4 + param_11,
            sparce_solver_::jl * 4 + param_11,sparce_solver_::ijl * 4 + param_11,
            sparce_solver_::l * 8 + param_12,sparce_solver_::d * 8 + param_12,
            sparce_solver_::iu * 4 + param_11,sparce_solver_::ju * 4 + param_11,
            sparce_solver_::iju * 4 + param_11,sparce_solver_::u * 8 + param_12,param_9,param_8,
            sparce_solver_::tmp * 8 + param_12);
    }
    if (*param_14 == 4) {
      nntc_(param_1,param_2,param_3,sparce_solver_::il * 4 + param_11,
            sparce_solver_::jl * 4 + param_11,sparce_solver_::ijl * 4 + param_11,
            sparce_solver_::l * 8 + param_12,sparce_solver_::d * 8 + param_12,
            sparce_solver_::iu * 4 + param_11,sparce_solver_::ju * 4 + param_11,
            sparce_solver_::iju * 4 + param_11,sparce_solver_::u * 8 + param_12,param_9,param_8,
            sparce_solver_::tmp * 8 + param_12);
    }
  }
  return 0;
}

