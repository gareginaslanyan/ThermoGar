
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* ys_to_ts(double, double) */

float10 __cdecl ys_to_ts(double param_1,double param_2)

{
  float10 fVar1;
  float10 fVar2;
  double local_1c;
  
  fVar1 = (float10)exp(__coefB * param_1);
  local_1c = ((param_2 - 298.15) * (param_2 - 298.15) * __coefE + (param_2 - 298.15) * __coefD + 1.0
             ) * (double)(fVar1 * (float10)__coefA);
  if (param_2 < 298.15) {
    local_1c = (double)(fVar1 * (float10)__coefA);
  }
  if (local_1c < 0.0001) {
    local_1c = 0.0001;
  }
  fVar1 = (float10)pow(0x4044000000000000,local_1c);
  fVar2 = (float10)pow((local_1c * 12.5) / (1.0 - local_1c),local_1c);
  return (float10)(double)(fVar2 * (float10)(double)((float10)((1.0 - local_1c) * param_1) * fVar1))
  ;
}

