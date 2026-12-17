import sys, math, json
sys.path.insert(0,'app')
import thermogar_jmatpro_temper as t
m=t.MatrixProperties(80e9,170e9,210e9,0.3)
rows=t.calculate_tempering([723.15,773.15,823.15,873.15],[1,10,100,1000,3600],0.42,m)
for r in rows:
    print(f"T={r['temperature_k']} t={r['time_s']}: R={r['radius_nm']:.4f} Fer={r['ferrite_strength_mpa']:.3f} Coh={r['cementite_strength_mpa']:.3f} YS={r['yield_strength_mpa']:.3f} TS={r['tensile_strength_mpa']:.3f} Hv={r['hardness_hv']:.3f} HRc={r['hardness_hrc']:.3f}")
print('ys_to_ts',t.ys_to_ts(852.207,298.15,'General Steel'))
print('ys_to_h',t.ys_to_h(852.207,298.15,'General Steel'))
