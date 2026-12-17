import sys, math
sys.path.insert(0,'app')
import thermogar_jmatpro_temper as t
x=0.42/100
f=t.equilibrium_m3c_mole_fraction(x); print('f',f)
r0=t.initial_radius_m(f); print('r0 m',r0,'nm',r0*1e9)
def evolve(T,time):
    D=t.carbon_diffusivity(T); g=t.growth_temperature_factor(T); R=8.3145; sig=1.0; Vm=7.16e-6
    r=r0
    for k in range(1,int(time)+1):
        A=5.0*math.pow(r0/r,3.0)+sig
        k1=8.0*D*A*g*Vm
        xx=k1/(9.0*R*T)
        r=math.pow(math.pow(math.pow(xx,1/3),3.0)+math.pow(r,3.0),1/3)
    fer=t.ferrite_strength_pa(T)
    cem=t.d_cem_strength(2*r,f,2.51e-10,80e9,3.1,170e9,210e9,0.3,0.03096,0.89,r0)
    return r,fer,cem,fer+cem
for T in [723.15,773.15,823.15,873.15]:
    for tm in [1,10,100,1000,3600]:
        r,fer,cem,ys=evolve(T,tm)
        print(f'T={T} t={tm}: r={r*1e9:.4f} nm Fer={fer/1e6:.3f} Cem={cem/1e6:.3f} YS={ys/1e6:.3f}')
