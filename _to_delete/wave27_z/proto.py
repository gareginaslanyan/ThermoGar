import math

R = 8.3144
D0 = 1.5e-5
Q = 136000.0
N_PTOA = dict(p=3.0, Nv=1e18, k=3.0e7, L0=2.5e-9)
N_FATOA = dict(p=3.0, Nv=1e18, k=1.0e7, L0=2.5e-9)


def D(T):
    return D0 * math.exp(-Q / (R * T))


def growth(k, T, dG):
    return max(k * D(T) * dG / (R * T), 0.0)


def NG_par(P, g):
    return P['Nv'] * (g ** P['p']) * (P['L0'] ** (3 - P['p']))


def getX(NG, x, p):
    return 1.0 - math.exp(-NG * (x ** p)) if NG > 0 else 0.0


def interp(xs, ys, x):
    n = len(xs)
    if n == 0:
        return 0.0
    if n == 1:
        return ys[0]
    asc = xs[0] < xs[-1]
    if (x < xs[0] and asc) or (xs[0] < x and not asc):
        i = 0
    elif (xs[-1] < x and asc) or (x < xs[-1] and not asc):
        i = n - 2
    else:
        i = 0
        for j in range(n - 1):
            if xs[j] <= x <= xs[j + 1] or xs[j + 1] <= x <= xs[j]:
                i = j
                break
    return ys[i] + ((ys[i + 1] - ys[i]) / (xs[i + 1] - xs[i])) * (x - xs[i])


def sim_cht(Ts, dGP, dGF, TA0, Aeq, Pea, Fer, Ini, Tst, rate):
    n = math.floor((Tst - 298.15) / 1.0) + 1
    T = [298.15 + i * 1.0 for i in range(n)]
    t = [(x - 298.15) / rate for x in T]
    aus = [0.0] * n
    pea = [0.0] * n
    fer = [0.0] * n
    tmpA = [0.0] * n
    tmpC = [0.0] * n
    f_p = 0.0
    f_f = 0.0
    p_not = 1
    f_not = 1
    p_comp = 0
    f_comp = 0
    for i in range(n):
        aus[i] = 0.0
        pea[i] = Pea
        fer[i] = Fer
        Dv = D(T[i])
        Ti = T[i]
        if Ti <= 1000.0:
            aus[i] = Ini
            pea[i] = Pea
            fer[i] = Fer
        elif Ti >= 1100.0:
            aus[i] = 1.0
            pea[i] = 0.0
            fer[i] = 0.0
            p_comp = 1
            f_comp = 1
        else:
            if not p_comp:
                dG = interp(Ts, dGP, Ti)
                g = growth(N_PTOA['k'], Ti, dG)
                N = NG_par(N_PTOA, g)
                dt = t[i] - t[i - 1]
                if p_not:
                    f_p = getX(N, dt, N_PTOA['p'])
                else:
                    if N > 0 and f_p < 1.0:
                        x = (-math.log(1.0 - f_p) / N) ** (1.0 / N_PTOA['p'])
                    elif N > 0:
                        x = math.inf
                    else:
                        x = 0.0
                    old = getX(N, x, N_PTOA['p'])
                    new = getX(N, x + dt, N_PTOA['p'])
                    f_p += new - old
                    if f_p >= 0.999:
                        p_comp = 1
                        f_p = 1.0
                p_not = 0
                pea[i] = (1.0 - f_p) * Pea
                tmpA[i] = f_p * Pea
            else:
                pea[i] = 0.0
                tmpA[i] = Pea
            if f_p < 0.1:
                aus[i] = tmpA[i]
            elif not f_comp:
                dGFv = interp(Ts, dGF, Ti)
                Aeqv = interp(TA0, Aeq, Ti)
                if f_not:
                    aus[i] = aus[i - 1] + Ini
                    fac = 1.0 - aus[i]
                    if aus[i] >= 0.01:
                        fac = 1 - 0.01
                    g = growth(N_FATOA['k'], Ti, dGFv * fac)
                    N = NG_par(N_FATOA, g)
                    dt = t[i] - t[i - 1]
                    f_f = getX(N, dt, N_FATOA['p'])
                else:
                    fac = 1.0 - aus[i - 1]
                    if aus[i - 1] >= 0.01:
                        fac = 1 - 0.01
                    g = growth(N_FATOA['k'], Ti, dGFv * fac)
                    N = NG_par(N_FATOA, g)
                    dt = t[i] - t[i - 1]
                    if N > 0 and f_f < 1.0:
                        x = (-math.log(1.0 - f_f) / N) ** (1.0 / N_FATOA['p'])
                    elif N > 0:
                        x = math.inf
                    else:
                        x = 0.0
                    old = getX(N, x, N_FATOA['p'])
                    new = getX(N, x + dt, N_FATOA['p'])
                    f_f += new - old
                if f_f >= 0.999:
                    f_f = 1.0
                f_not = 0
                tmpC[i] = f_f * Fer
                aus[i] = tmpA[i] + tmpC[i] + Ini
                if aus[i] > Aeqv:
                    aus[i] = Aeqv
                fer[i] = 1.0 - pea[i] - aus[i]
            else:
                aus[i] = aus[i - 1]
                fer[i] = fer[i - 1]
                pea[i] = pea[i - 1]
    return dict(T=T, t=t, aus=aus, pea=pea, fer=fer, fp=f_p, ff=f_f,
                flags=(p_comp, f_comp, p_not, f_not))


if __name__ == '__main__':
    Ts = [1000.0, 1100.0]
    dGP = [1000.0, 2500.0]
    dGF = [500.0, 1500.0]
    TA0 = [1000.0, 1050.0, 1100.0]
    Aeq = [0.1, 0.35, 1.0]
    for rate in (0.1, 1.0, 10.0):
        r = sim_cht(Ts, dGP, dGF, TA0, Aeq, 0.25, 0.75, 0.0, 1150.0, rate)
        vals = []
        for T in [1000, 1010, 1020, 1030, 1040, 1050, 1060, 1070, 1080, 1090, 1100]:
            i = round(T - 298.15)
            vals.append(round(r['aus'][i], 4))
        print('rate', rate, 'aus:', vals)
        print('  first>0.01', next((round(T, 2) for T, a in zip(r['T'], r['aus']) if a > 0.01), None),
              'first>.99', next((round(T, 2) for T, a in zip(r['T'], r['aus']) if a > 0.99), None))
        i1050 = round(1050 - 298.15)
        print('  T=1050: t', r['t'][i1050], 'aus', r['aus'][i1050], 'pea', r['pea'][i1050], 'fer', r['fer'][i1050])

