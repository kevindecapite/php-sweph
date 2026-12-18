# Kinds of positions

The Swiss Ephemeris computes positions as seen from different centres, and as apparent, true or astrometric positions.

| Position       | seen from                                                      | flag or function                     |
|----------------|----------------------------------------------------------------|--------------------------------------|
| geocentric     | centre of the Earth (default)                                  | -                                    |
| topocentric    | observer on the surface of the Earth                           | `SEFLG_TOPOCTR`, with [swe_set_topo()]{.fn}   |
| heliocentric   | centre of the Sun                                              | `SEFLG_HELCTR`                         |
| barycentric    | centre of gravity of the solar system, close to the centre of the Sun | `SEFLG_BARYCTR`                 |
| planetocentric | centre of another body of the solar system (planet, moon, asteroid) | [swe_calc_pctr()]{.fn}                      |

## Apparent, true and astrometric positions

"Apparent" means that the position where we see the planet is used, not the one where it actually is. Because the light\'s speed is finite, a planet is never seen exactly where it is (see [How a position is computed](#how-a-position-is-computed): light-time and aberration). Astronomers therefore make a difference between apparent and true positions. This effect is at most about 1 arc minute (Mercury). Traditional astrology works with apparent positions, which are the default; true positions are computed with `SEFLG_TRUEPOS`.

Most astrological ephemerides provide apparent positions. However, the use of apparent positions presupposes that astrological effects can be derived from one of the four fundamental forces of physics. On the other hand, many astrologers believe that astrological \"effects\" are a synchronistic phenomenon analogous to the quantum entanglement in quantum physics. If that were correct, they may consider to work with true positions. True positions (rather than apparent ones) were given in \"The Complete Planetary Ephemeris 1950-2000 A.D.", Hieratic Publishing Co., 1975.

Moreover, the Swiss Ephemeris supports so-called astrometric positions (`SEFLG_ASTROMETRIC`), which are used by astronomers when they measure positions of celestial bodies with respect to fixed stars. Astrometric positions are not used by astrologers.

## Topocentric positions

More precisely speaking, common ephemerides tell us the position where the observer would see a planet if they stood in the center of the Earth and could see the sky. However, it has often been argued that a planet's position ought to be referred to the geographic position of the observer (or the birth place). This can make a difference of several arc seconds with the planets and even more than a degree with the Moon! Such a position referred to the birth place is called the *topocentric* planetary position. The observation of transits over the Moon may help to find out whether or not this method works better.

For topocentric calculations, we need not only the geographic position, but also the altitude above sea. An altitude of 3000 m (e.g. Mexico City) could make a difference of more than 1 arc second with the Moon. With other bodies, this effect is of the amount of a 0.01".

Geographic coordinates and altitudes refer to the WGS84 ellipsoid (a = 6378137 m, 1/f = 298.257223563), as with GPS and *Horizons*. Note, however, that altitudes on maps and geographic works are measured relative to the geoid, i.e. the equipotential surface that represents the mean sea level. The geoid differs from the ellipsoid by between +85 and -105 m, depending on the geographic location. Local irregularities of the geoid have been neglected. The resulting error with lunar topocentric positions could reach about 0.06 arcsec with *Horizons*. SE's topocentric lunar positions can differ from JPL *Horizons* positions by 0.1 arc sec. With the planets, the agreement is a lot better.

With the lunar nodes and apogees, SE does not make a difference between topocentric and geocentric positions. There are many ways to define these points. The simplest one is to understand them as axes rather than points somewhere in space. In this case, the geocentric and the topocentric positions are identical, because an axis is an infinite line that always points to the same direction, independent of the observer\'s position.

