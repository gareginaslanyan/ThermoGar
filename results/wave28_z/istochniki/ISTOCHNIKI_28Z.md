# 28-З — источники (DOI/название/что взято)

Все числа сверены с доступным источником (абстракт/PDF/полный текст, где был
доступен).  Недоступные источники перечислены внизу — числа из них НЕ
подставлялись.

## SFE — формула

| DOI / ссылка | Авторы, год, название | Что взято |
|---|---|---|
| DOI 10.1007/BF02659822 | G.B. Olson, M. Cohen, *A general mechanism of martensitic nucleation: Part I. General concepts and the FCC→HCP transformation*, Metall. Trans. A 7 (1976) 1897–1904 | форма γ_SFE = n·ρ·(ΔG^(γ→ε) + E_str) + 2σ(n); для внутреннего дефекта (n=2) → γ = 2ρΔG + 2σ. Уравнение процитировано по открытому обзору Derimow/Benzing/Weeks (Cryogenics 2025, DOI 10.1016/j.cryogenics.2025.104105) |
| DOI 10.1016/0364-5916(78)90010-X | A.P. Miodownik, *The calculation of stacking fault energies in FeNiCr alloys*, CALPHAD 2(3) (1978) 207–226 | исходная CALPHAD-формулировка SFE; первая страница: дефект упаковки ≈ две CPH-слоя + поверхностная энергия на границах (тот же множитель 2) |
| DOI 10.1016/j.msea.2004.01.059 | S. Allain, J.-P. Chateau, O. Bouaziz, S. Migot, N. Guelton, *Correlations between the calculated stacking fault energy and the plasticity mechanisms in Fe–Mn–C alloys*, Mater. Sci. Eng. A 387–389 (2004) 158–162 | явная формула Γ = 2ρΔG^(γ→ε) + 2σ; ρ = 4/(√3·a²·N_A); σ = 8 мДж/м² |
| DOI 10.1007/s11661-009-0050-8 | A. Saeed-Akbari, J. Imlau, U. Prahl, W. Bleck, Metall. Mater. Trans. A 40 (2009) 3076–3090 | σ в диапазоне 5–15 мДж/м² |
| DOI 10.1016/j.actamat.2010.11.048 (Curtze 2011) | S. Curtze, V.-T. Kuokkala и др., *Thermodynamic modeling of the stacking fault energy of austenitic steels*, Acta Mater. 59(3) (2011) 1068–1076 | σ = 8 мДж/м² (2σ = 16 мДж/м²) |

## SFE — экспериментальные значения

| Материал | SFE, мДж/м² | T | Метод | Источник |
|---|---:|---|---|---|
| Ni (чист.) | 120–130 | RT | слабопучковая ПЭМ | C.B. Carter, S.M. Holmes, Phil. Mag. 35(5) (1977) 1161–1172, DOI 10.1080/14786437708232942 |
| Cu (чист.) | 41 ± 9 | RT | слабопучковая ПЭМ | D.J.H. Cockayne, M.L. Jenkins, I.L.F. Ray, Phil. Mag. 24(192) (1971) 1383–1392, DOI 10.1080/14786437108217419 |
| Ag (чист.) | 16.3 ± 1.7 | RT | слабопучковая ПЭМ | тот же Cockayne/Jenkins/Ray 1971 |
| Al (чист.) | 135 ± 20 | RT | кинетика переползания петель | P.S. Dobson, P.J. Goodhew, R.E. Smallman, Phil. Mag. 16 (1967) 9–22, DOI 10.1080/14786436708229253 |
| AISI 304L / 304 | 18 / 21 (диапазон ~14–21) | RT | XRD (Schramm–Reed) | R.E. Schramm, R.P. Reed, Metall. Trans. A 6(7) (1975) 1345–1351, DOI 10.1007/BF02641927 |
| AISI 316 | 78 (XRD); ~18–28 (ПЭМ) | RT | XRD vs слабопучковая ПЭМ | Schramm & Reed 1975 (выше); ПЭМ — по Taketomi et al. (OSTI purl/1514556), цит. Latanision & Ruff 1971 и др. |

## Теплопроводность λ(T) — экспериментальные данные

| Материал | T | λ, Вт/(м·К) | Источник |
|---|---|---|---|
| Al (FCC) | −73/0/127/327/527 °C | 237/236/240/232/220 | Engineering ToolBox d_858 (сверка с TPRC/CRC) |
| Ni (FCC) | −73/0/127/327/527/727/927 °C | 106/94/80.1/65.5/67.4/71.8/76.1 | Engineering ToolBox d_858 |
| Fe (BCC) | −73/0/127/327/527/727/927 °C | 94/83.5/69.4/54.7/43.3/32.6/28.2 | Engineering ToolBox d_858 (300 K = 80) |
| Ti (HCP α) | −73/0/127/327/527/727/927 °C | 24.5/22.4/20.4/19.4/19.7/20.7/22 | Engineering ToolBox d_858 |
| 316L (FCC) | 300–1700 K | 13.96/15.53/17.10/18.68/20.25/21.82/23.39/24.96/26.53/28.10/…/35.96 | C.S. Kim, *Thermophysical properties of stainless steels*, ANL-75-55 (1975), Table 10, DOI 10.2172/4152287 (первичный источник; прочитан Table 10) |
| 316L (сверка) | Table 20 | те же числа Kim 1975 | Mason et al., PNNL-38301 (2025) |

## Недоступно (числа НЕ подставлялись)

* Ho, Powell & Liley (1972), J. Phys. Chem. Ref. Data 1, 279 — платный (только абстракт).
* Touloukian et al., TPRC Vol. 1 — книга, недоступна.
* Olson & Cohen 1976 полный текст — платный; точное численное σ из первоисточника не читано (взят диапазон 10–15 мДж/м² по вторичному обзору).
* Miodownik 1978 полный текст — платный (только первая страница).
* Allain 2004 полный текст — σ=8 мДж/м² подтверждено по цитирующим диссертациям/ESM, не по полному тексту.
