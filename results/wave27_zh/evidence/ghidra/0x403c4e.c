
/* dOrowan(double, double, double, double, double) */

float10 __cdecl dOrowan(double param_1,double param_2,double param_3,double param_4,double param_5)

{
  float10 fVar1;
  float10 fVar2;
  float10 fVar3;
  double local_14;
  
  local_14 = param_1 / 2.0;
  fVar2 = (float10)sqrt(2.0943953333333334 / param_2);
  fVar1 = (float10)local_14;
  if (local_14 <= param_3) {
    local_14 = param_3;
  }
  fVar3 = (float10)log(local_14 / param_3);
  return (float10)((double)(fVar3 * (float10)(((param_4 * 1.2 * param_3) /
                                              ((double)(((float10)1.23 * fVar2 -
                                                        (float10)1.632993161855452) * fVar1) *
                                              6.283186)) * 0.84)) * param_5);
}

