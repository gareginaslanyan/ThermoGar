import sys, json
sys.path.insert(0,'app')
import thermogar_jmatpro_temper as t
m=t.MatrixProperties(80e9,170e9,210e9,0.3)
print('f',repr(t.equilibrium_m3c_from_wt_percent(0.42)))
print('r0',repr(t.initial_radius_m(t.equilibrium_m3c_from_wt_percent(0.42))))
for T in [723.15,773.15,823.15,873.15]:
 print('T',T,'D',repr(t.carbon_diffusivity(T)),'g',repr(t.growth_temperature_factor(T)),'fer',repr(t.ferrite_strength_pa(T)))
p=t.tempering_point(773.15,3600,0.42,m)
for k,v in p.items(): print(k,repr(v))
print('doro',repr(t.d_orowan(2*69.2222e-9,0.062915,2.51e-10,80e9,3.1)))
print('dcem',repr(t.d_cem_strength(2*69.2222e-9,0.062915,2.51e-10,80e9,3.1,170e9,210e9,0.3,0.03096,0.89,1.4428843532354752e-08)))
print('hrc',repr(t.hrc_from_hv(600.0)))
print('ys_ts',repr(t.ys_to_ts(852.207,298.15)), repr(t.ys_to_ts(500,298.15)))
print('ys_h',repr(t.ys_to_h(852.207,298.15)), repr(t.ys_to_h(500,298.15)))
