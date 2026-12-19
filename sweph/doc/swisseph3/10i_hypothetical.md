
## I. Hypothetical bodies: background

*(Moved from section 2.7, 25-nov-26.)*

### Uranian planets (Hamburg planets: Cupido, Hades, Zeus, Kronos, Apollon, Admetos, Vulkanus, Poseidon)

There have been discussions whether these factors are to be called \'planets\' or \'Transneptunian points\'. However, their inventors, the German astrologers Witte and Sieggrün, considered them to be planets. Moreover, they behave like planets in as far as they circle around the Sun and appear to be subject to its gravity.

On the other hand, if we look at their orbital elements, it is obvious that these are highly unrealistic. Some of their orbits are perfect circles, which is not possible in reality. The inclination of the orbits is zero, which is very improbable, too. The revised elements published by James Neely in Matrix Journal VII (1980) show small eccentricities for the four Witte planets, but they are still smaller than the eccentricity of Venus which has an almost circular orbit. This is again very improbable.

There are even more problems. An ephemeris computed with such elements describes an unperturbed motion, i.e. it takes into account only the Sun\'s gravity, not the gravitational influences of the other planets. This may result in an error of a degree within the 20th century, and greater errors for earlier centuries.

Also note that none of the real transneptunian objects that have been discovered since 1992 can be identified with any of the Uranian planets.

SE uses James Neely\'s revised orbital elements, because they allegedly agree better with the original position tables of Witte and Sieggrün.

The hypothetical planets can be used with any of the two ephemeris flags (compressed Swiss Ephemeris or original JPL ephemeris). The solar position required for geocentric positions will then be taken from the ephemeris specified.

### Transpluto (Isis)

This hypothetical planet was postulated 1946 by the French astronomer M.E. Sevin because of otherwise unexplainable gravitational perturbations in the orbits of Uranus and Neptune. In telescope observations, no such planet was discovered. All of the transneptunian bodies that have been discovered since 1992 are very different from Isis-Transpluto.

Sevin's theory has been superseded by other attempts during the following decades, which proceeded from better observational data. They resulted in bodies and orbits completely different from what astrologers know as \'Isis-Transpluto\'.

Sevin\'s Transpluto is computed from a simple Kepler ellipse, without an orbital inclination and disregarding the perturbations by other planets\' gravities. The resulting ephemeris could at best give a very rough position. Note that Neptune was more than a degree away from its theoretical position predicted by Leverrier and Adams.

(The small ecliptic latitude in positions of Transpluto results from the fact that its orbital elements are referred to epoch 5 October 1772, whereas the orientation of the ecliptic changes with time.)

The elements used by SE were taken from \"Die Sterne\" 3/1952, p. 70. The article does not say which equinox they are referred to. Therefore, we fitted it to the ephemeris of Isis by the German publisher ASTRON which apparently used the equinox of 1945 (which, however, is rather unusual!). (*Ephemeriden, 1850-2050, Ceres, Pallas, Juno, Vesta, Cheiron, Isis*, ASTRON-Verlag Hamburg, Germany, 1988.)

### Harrington

This is another attempt to predict Planet X\'s orbit and position from perturbations in the orbits of Uranus and Neptune. It was published in The Astronomical Journal 96(4), October 1988, p. 1476ff. Its precision is meant to be of the order of +/- 30 degrees. According to Harrington there was also the possibility that it was actually located in the opposite constellation, i.e. Taurus instead of Scorpio. The planet has a mean solar distance of about 100 AU and a period of about 1000 years.

### Nibiru

A highly speculative planet derived from the theory of Zecharia Sitchin, a \"paleoastronomer\" and alleged sumerologist. The orbital elements have been supplied by Christian Woeltge, Hannover. This planet is at least interesting because of its bizarre orbit. It moves in clockwise direction and has a period of 3600 years. Its orbit is extremely eccentric. It has its perihelion within the asteroid belt, while its aphelion lies at about 12 times the mean distance of Pluto. Despite its retrograde motion, it seems to move counterclockwise in recent centuries like the other planets. The reason is that it is so slow that it does not even compensate the precession of the equinoxes.

### Vulcan

This is a 'hypothetical' planet inside the orbit of Mercury (not identical to the "Uranian" planet Vulkanus). Orbital elements according to L.H. Weston. Note that the speed of this "planet" does not agree with the Kepler laws. It is too fast by 10 degrees per year.

### Selena/White Moon

This is a 'hypothetical' second Moon of the Earth (or a third one, after the "Black Moon"), introduced by the Russian astrologer Pavel Globa in the 1980s (<https://heavensmoon.co.uk/what-is-white-moon-selena/>, retrieved 31 oct. 2026). Its distance from the Earth is more than 20 times the distance of the Moon and it moves around the Earth in 7 years. Its orbit is a perfect, unperturbed circle. The physical existence of such a body is not possible. The gravities of Sun, Earth, and Moon would strongly perturb its orbit.

### Dr. Waldemath's Black Moon

This is another hypothetical second Moon of the Earth, postulated by a Dr. Waldemath in the Monthly Wheather Review 1/1898. Its distance from the Earth is 2.67 times the distance of the Moon, its daily motion about 3 degrees. The orbital elements have been derived from Waldemath's original data. There are significant differences from elements used in earlier versions of Solar Fire, due to different interpretations of the values given by Waldemath. After a discussion between Graham Dawson and Dieter Koch it has been agreed that the new solution is more likely to be correct. The new ephemeris does not agree with Delphine Jay's ephemeris either, which is obviously inconsistent with Waldemath's data.

This body has never been confirmed. With its alleged 700-km diameter and an apparent diameter of 2.5 arc min, it should have been detected very soon after Waldemath's publication.

### The Planets X of Leverrier, Adams, Lowell and Pickering

These are the hypothetical planets that have led to the discovery of Neptune and Pluto or at least have been brought into connection with them. Their enormous deviations from true Neptune and Pluto may be interesting for astrologers who work with hypothetical bodies. E.g. the ephemerides of Leverrier and Adams are good only around the 1840ies, the discovery epoch of Neptune. To check this, call the program swetest as follows:

    swetest -p8 -dU -b1.1.1770 -n8 -s7305 -hel -fPTLBR -head

(i.e.: compute planet 8 (Neptune) - planet \'U\' (Leverrier), from 1.1.1770, 8 times, in 7305-day-steps, heliocentrically. You can do this from the Internet web page [swetest.htm](https://www.astro.com/swisseph/swetest.htm). The output will be:)

|  |  | **difference in  longitude** | **difference in  latitude** | **difference in  solar distance** |
|---|---|---|---|---|
| Nep-Lev | 01.01.1770 | -18°0'52.3811 | 0°55'0.0332 | -6.610753489 |
| Nep-Lev | 01.01.1790 | -8°42'9.1113 | 1°42'55.7192 | -4.257690148 |
| Nep-Lev | 02.01.1810 | -3°49'45.2014 | 1°35'12.0858 | -2.488363869 |
| Nep-Lev | 02.01.1830 | -1°38'2.8076 | 0°35'57.0580 | -2.112570665 |
| Nep-Lev | 02.01.1850 | 1°44'23.0943 | -0°43'38.5357 | -3.340858070 |
| Nep-Lev | 02.01.1870 | 9°17'34.4981 | -1°39'24.1004 | -5.513270186 |
| Nep-Lev | 02.01.1890 | 21°20'56.6250 | -1°38'43.1479 | -7.720578177 |
| Nep-Lev | 03.01.1910 | 36°27'56.1314 | -0°41'59.4866 | -9.265417529 |

It can be seen that the error is in about 2 degrees between 1830 and 1850 and grows very fast beyond that period.

