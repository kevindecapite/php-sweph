# ΔT (Delta T)

*ΔT is the difference between Terrestrial Time, used for the ephemerides, and Universal Time, used for houses and sidereal time. The Swiss Ephemeris uses the values of Morrison et al. (2021) from -720 to 1962, the formula of JPL Horizons before -720, and the values of the Astronomical Almanac and the IERS from 1962 on.*

Ephemerides of planets are calculated using so called *Terrestrial Time* (which replaces former *Ephemeris Time* (ET)). Terrestrial time is a perfectly uniform time measure based on atomic clocks (SI seconds). Computations of sidereal time and houses, on the other hand, are calculated using *Universal Time* (UT). Universal Time is based on the rotational period of the Earth (the day), which is not perfectly uniform. The difference between TT (ET) and UT is called ΔT ("Delta T"), and is defined as ΔT = TT -- UT.

The Earth\'s rotation decreases slowly at the rate of roughly 0.5 -- 1 second per year, but in an irregular and unpredictable way. The value of ΔT cannot be calculated with accuracy for the future or the remote past. Exact values of ΔT can only be determined in hindsight from astronomical observations. Observations of solar and lunar eclipses made by ancient Babylonians, Chinese, Greeks, Arabs, and scholars of the European Renaissance and early Modern Era can be used to determine the approximate value of ΔT for historical epochs after 720 BCE. For the more remote past or for the future, estimations must be made. Numerous occultations of stars by the Moon have provided more exact values for ΔT for epochs after 1700. Since 1962, ΔT has been determined from extremely accurate measurements of the Earth rotation by the *International Earth Rotation and Reference Systems Service* (IERS).

The Swiss Ephemeris uses the ΔT values published in:

-   Morrison, L.V., Stephenson, F.R., Hohenkerk, C.Y., and Zawilski, M., \"Addendum 2020 to 'Measurement of the Earth\'s rotation: 720 BC to AD 2015'\", Royal Society Proceedings A 477 (2021),

    <https://royalsocietypublishing.org/rspa/article/477/2246/20200776/82346/Addendum-2020-to-Measurement-of-the-Earth-s>, retrieved 18 October 2026.

These values are used for the years -720 to 1962. Before -720, we use the formula given in the manual of JPL Horizons (<https://ssd.jpl.nasa.gov/horizons/manual.html#frames>, chapter "Universal Time (TDB -> UT Conversion)"), so that our values agree with Horizons. From 1962 on, we use the values provided by the Astronomical Almanac, pp. K8-9, and by the IERS. From 1974 on, ΔT can be calculated from data of the IERS:

-   (UT1-TAI) from: <https://datacenter.iers.org/data/latestVersion/EOP_C01_IAU2000_1900-now.txt>

-   (UT1-UTC, daily values) from: <https://datacenter.iers.org/data/latestVersion/EOP_20u24_C04_0h_dPsi_dEps_1962-now.txt> (retrieved 20 October 2026)

ΔT = TAI-UT1 + 32.184 sec = (TAI-UTC) - (UT1-UTC) + 32.184 sec

Monthly values of ΔT can be found here:

-   ΔT (3 months behind): <http://maia.usno.navy.mil/ser7/deltat.data>, retrieved 6 April 2026

-   ΔT predictions: <https://maia.usno.navy.mil/ser7/deltat.preds>, retrieved 6 April 2026

For epochs before 1962, the ΔT function of the Swiss Ephemeris adjusts for a value of secular tidal acceleration ndot that is consistent with the ephemeris used (DE441 has ndot = -25.936 arcsec/cty^2^, DE431 has ndot = -25.80 arcsec/cty^2^). The ΔT values of Morrison et al. (2021) are based on ndot = -25.82 arcsec/cty^2^, those of the Astronomical Almanac on ndot = -26 arcsec/cty^2^.

For the time after the last tabulated value, we use a polynomial of 3rd degree based on data given by Stephenson, Morrison and Hohenkerk (2016) until the year 2500, and a parabola after that. A linear term is added that makes a slow transition from the table to the formula over a period of 100 years.

References

-   Borkowski, K. M., \"ELP2000-85 and the Dynamical Time - Universal Time relation,\" Astronomy and Astrophysics 205, L8-L10 (1988)

-   Chapront-Touze, Michelle, and Jean Chapront, Lunar Tables and Programs from 4000 B.C. to A.D. 8000, Willmann-Bell 1991

-   Espenak, Fred, and Jean Meeus, "Five-millennium Catalog of Lunar Eclipses --1900 to +3000", 2009, p. 18ff.,

    <http://eclipse.gsfc.nasa.gov/5MCSE/TP2009-214174.pdf> (retrieved 6 April 2026) .

-   Explanatory Supplement of the Astronomical Almanac, University Science Books, 1992, Mill Valley, CA, p. 265ff.

-   Morrison, L. V. and F. R. Stephenson, Sun and Planetary System, vol 96,73 eds. W. Fricke, G. Teleki, Reidel, Dordrecht (1982)

-   Morrison, L. V., and F.R. Stephenson, "Historical Values of the Earth's Clock Error T and the Calculation of Eclipses", JHA xxxv (2004), pp.327-336

-   Stephenson, F. R., and L. V. Morrison, \"Long-term changes in the rotation of the Earth: 700 BCE to CE 1980\", Philosophical Transactions of the Royal Society of London, Series A 313, 47-70 (1984)

-   Stephenson, F. R., and M. A. Houlden, Atlas of Historical Eclipse Maps, Cambridge U. Press (1986)

-   Stephenson, F.R. & Morrison, L.V., \"Long-Term Fluctuations in the Earth\'s Rotation: 700 BCE to CE 1990\", in: Philosophical Transactions of the Royal Society of London, Ser. A, 351 (1995), 165-202.

-   Stephenson, F. Richard, Historical Eclipses and Earth\'s Rotation, Cambridge U. Press (1997)

-   Stephenson, F.R., Morrison, L.V., and Hohenkerk, C.Y., \"Measurement of the Earth\'s Rotation: 720 BCE to CE 2015\", Royal Society Proceedings A, 7 Dec 2016,

    [http://rspa.royalsocietypublishing.org/lookup/doi/10.1098/rspa.2016.0404](https://royalsocietypublishing.org/doi/10.1098/rspa.2016.0404), retrieved 6 April 2026.

-   Morrison, Zawilski, Hohenkerk and Stephenson, \"Addendum 2020 to 'Measurement of the Earth's rotation: 720 BC to AD 2015'\", Royal Society Proceedings A, 17 Feb 2021,

    <https://royalsocietypublishing.org/rspa/article/477/2246/20200776/82346/Addendum-2020-to-Measurement-of-the-Earth-s> (retrieved 18 October 2026)

-   For a comprehensive collection of publications and formulae, see R.H. van Gent at\
    <https://webspace.science.uu.nl/~gent0113/deltat/deltat_modern.htm>, retrieved 6 April 2026.

