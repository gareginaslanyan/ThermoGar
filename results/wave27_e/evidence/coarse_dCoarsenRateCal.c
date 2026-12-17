/*
 * coarse.exe :: dCoarsenRateCal (VA 0x40656c)
 * _ZN... mangled: __Z15dCoarsenRateCalddddddd
 * Evidence: REA 6.9.0 + Ghidra 12.2, 17.12.2026, ephemeral read-only analysis.
 * coarse.exe sha256 ce6b52efcaeed2df3be927b9fe1ec81a0117c7e4d7e7bc375973b018a7db660e.
 * Аргументы (cdecl, x87): sigma, D_eff, N_alpha, Vm, phi, N_beta, T.
 * Constants were additionally verified in the binary double pool:
 *   0x451310=8.0 0x451318=9.0 0x451320=8.3144 0x451328=0.3333
 *   0x451330=3600.0 0x451338=1e9
 */

/* dCoarsenRateCal(double, double, double, double, double, double, double) */

float10 __cdecl
dCoarsenRateCal(double param_1,double param_2,double param_3,double param_4,double param_5,
               double param_6,double param_7)

{
  double dVar1;
  float10 fVar2;
  float10 fVar3;
  
  fVar2 = (float10)std::pow(param_6 - param_3,2);
  fVar2 = pow((double)((float10)((1.0 - param_3) * param_2 * 8.0 * param_1 * param_3 * param_4) /
                      ((float10)(param_5 * 9.0 * 8.3144 * param_7) * fVar2)),0.3333);
  fVar3 = pow(3600.0,0.3333);
  dVar1 = (double)((float10)(double)fVar2 * (float10)1000000000.0 * fVar3);
  return (float10)(dVar1 + dVar1);
}

