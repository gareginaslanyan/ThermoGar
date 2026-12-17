import sys,math
sys.path.insert(0,'app')
import thermogar_jmatpro_temper as t
m=t.MatrixProperties(80e9,170e9,210e9,0.3)
c=t._constants_for_run(None)
for fguess in [0.062915,6.5385]:
    r0=math.pow(0.2387318563789152*fguess/5e21,1/3)
    print('f',fguess,'r0nm',r0*1e9)
    T=773.15; D=t.carbon_diffusivity(T); g=t.growth_temperature_factor(T)
    for tm in [1,10,100,1000,3600]:
        rr=r0
        for k in range(1,tm+1):
            rr=t._radius_step(rr,r0,T,D,g,c)
        fer=t.ferrite_strength_pa(T)
        try:
            cem=t.d_cem_strength(2*rr,fguess,2.51e-10,80e9,3.1,170e9,210e9,0.3,0.03096,0.89,r0)
            ys=(fer+cem)/1e6
            hv=t.ys_to_h(ys) if 0<ys<3500 else float('nan')
            print(' t',tm,'rnm',rr*1e9,'fer',fer/1e6,'cem',cem/1e6,'ys',ys,'hv',hv)
        except Exception as e: print('err',e)
