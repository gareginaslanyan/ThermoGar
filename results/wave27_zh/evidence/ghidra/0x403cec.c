
/* dCemStrength(double, double, double, double, double, double, double, double, double, double,
   double) */

float10 __cdecl
dCemStrength(double param_1,double param_2,double param_3,double param_4,double param_5,
            double param_6,double param_7,double param_8,double param_9,double param_10,
            double param_11)

{
  float10 fVar1;
  float10 fVar2;
  float10 fVar3;
  float10 fVar4;
  float10 fVar5;
  float10 fVar6;
  double local_c;
  
  local_c = param_1 / 2.0;
  if (local_c <= param_3) {
    local_c = param_3;
  }
  fVar1 = (float10)pow((param_11 / local_c) * param_10,0x3ff8000000000000);
  fVar2 = (float10)pow((param_6 * 3.0 * param_9) /
                       ((param_7 + param_7) / (param_8 + 1.0) + param_6 * 3.0),0x3ff8000000000000);
  fVar3 = (float10)pow(local_c / param_3,0x3fe0000000000000);
  fVar4 = (float10)pow(0x3fde8ec8a4aeacc4,0x3fe0000000000000);
  fVar5 = (float10)pow(param_2,0x3fe0000000000000);
  fVar6 = (float10)dOrowan(param_1,param_2,param_3,param_4,param_5);
  return (float10)(double)fVar6 +
         (float10)(double)(fVar5 * (float10)(double)((float10)(double)((float10)(double)((float10)(
                                                  double)(fVar1 * (float10)param_5 *
                                                         (float10)param_4) * fVar2) * fVar3) * fVar4
                                                  ));
}

