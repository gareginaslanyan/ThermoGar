import sys, math
sys.path.insert(0,'app')
import thermogar_jmatpro_temper as t
f=0.062915; b=2.51e-10; G=80e9; M=3.1; B=170e9; E=210e9; nu=0.3; dg=0.03096; coh=0.89; r0=1.4428843532354752e-08
for r in [20e-9,50e-9,69.22223554527216e-9]:
 print('r',r,'dOrowan(2r)=',repr(t.d_orowan(2*r,f,b,G,M)))
 print('  dCem(2r,r0)=',repr(t.d_cem_strength(2*r,f,b,G,M,B,E,nu,dg,coh,r0)))
print('dOrowan tiny=',t.d_orowan(2*1e-11,f,b,G,M))
print('dCem 2r with r0==r:',repr(t.d_cem_strength(2*50e-9,f,b,G,M,B,E,nu,dg,coh,50e-9)))
print('D 773.15',repr(t.carbon_diffusivity(773.15)))
print('g 773.15',repr(t.growth_temperature_factor(773.15)))
print('fer 298.15',repr(t.ferrite_strength_pa(298.15)))
print('hrc600',repr(t.hrc_from_hv(600.0)))
print('ys500',repr(t.ys_to_ts(500,298.15)),repr(t.ys_to_h(500,298.15)))
print('ys500 at 398.15',repr(t.ys_to_ts(500,398.15)),repr(t.ys_to_h(500,398.15)))
print('ys9999',repr(t.ys_to_ts(9999,298.15)),repr(t.ys_to_h(9999,298.15)))
