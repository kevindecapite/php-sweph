
## J. Computation of positions: details

*(Moved from sections 2.1.4 and 2.1.5, 25-nov-26.)*

### The details of coordinate transformation

The following conversions are applied to the coordinates after reading the raw positions from the ephemeris files:

**Correction for light-time**

Since a planet\'s light needs time to reach the Earth, it is never seen where it actually is, but where it was some time ago. Light-time amounts to a few minutes with the inner planets and a few hours with distant planets like Uranus, Neptune and Pluto. For the Moon, the light-time correction is about one second. With planets, light-time correction may be of the order of 20" in position, with the Moon 0.5"

**Conversion from the solar system barycenter to the geocenter**

Original JPL data are referred to the center of the gravity of the solar system. Apparent planetary positions are referred to an imaginary observer at the center of the Earth.

**Light deflection by the gravity of the Sun**

In the gravitational fields of the Sun and the planets, light rays are bent. However, within the solar system only the Sun has enough mass to deflect light significantly. Gravity deflection is greatest for distant planets and stars, but never greater than 1.8". When a planet disappears behind the Sun, the Explanatory Supplement recommends to set the deflection = 0. To avoid discontinuities, we chose a different procedure. See Appendix A.

**"Annual" aberration of light**

The velocity of light is finite, and therefore the apparent direction of a moving body from a moving observer is never the same as it would be if both the planet and the observer stood still. For comparison: If you run through the rain, the rain seems to come from ahead even though it actually comes from above. Aberration of a planet's light may reach 20".

**Frame Bias (ICRS to J2000)**

JPL ephemerides since DE403/DE404 are referred to the International Celestial Reference System, a time-independent, non-rotating reference system which was introduced by the IAU in 1997. The planetary positions and speed vectors are rotated to the J2000 system. This transformation makes a difference of only about 0.0068 arc seconds in right ascension.

**Precession**

Precession is the motion of the vernal equinox on the ecliptic. It results from the gravitational pull of the Sun, the Moon, and the planets on the equatorial bulge of the Earth. After the correction for *frame bias*, the planetary positions are referred to the mean equinox of the year 2000. After the application of the precession matrix, we get apparent planetary positions referred to the mean equinox of date.

We use the precession model Vondrák & alii (2011) for the period between the years 0 and 4000 and make a smooth transition to precession Owen (1990) within 200 years before and after this period. Owen's precession is also used by JPL Horizons for long-term ephemerides. With Vondrák's precession, ecliptic latitudes of the Sun are not good in the remote past.

**Nutation (true equinox of date)**

Nutation is a short-period oscillation of the vernal equinox. It results from the Moon's gravity pulling on the equatorial bulge of the Earth. The period of nutation is identical to the period of a cycle of the lunar node, i.e. 18.6 years. The difference between the true and the mean vernal point is always below 17". The Swiss Ephemeris uses the nutation model IAU 2000B (Mathews).

IAU 2000B is used instead of the full model IAU 2000A for speed: with IAU 2000A, [swe_calc()]{.fn} of the Moon at a new date takes five times as long. The two fixed offsets that IAU 2000B has in place of the planetary terms (-0.135 mas in longitude, +0.388 mas in obliquity) are not applied either. Between 1900 and 2100, the celestial pole of date therefore differs from that of IAU 2000A by up to 1.4 mas (with the offsets, it would be 1.1 mas). The authors keep this model as the default (November 2026).

**Transformation from equatorial to ecliptic coordinates**

After all the conversions described above, we have arrived at equatorial cartesian coordinates relative to the true equinox of date. In a final step we transform the equatorial cartesian coordinates into ecliptic polar coordinates.

**On the handling of planetary velocities**

For *precise speed* of the planets and the Moon, we had to make a special effort, because the *Explanatory Supplement* does not give algorithms that apply the above-mentioned transformations to speed. The easiest way would have been to compute three positions in a small interval and determine the speed from the derivation of the parabola going through them. However, double float calculation does not guarantee a precision better than 0.1"/day. Depending on the time difference between the positions, speed is either good near station or during fast motion. Derivation from more positions and higher order polynomials would not help either.

For these reasons, we worked out a way to apply directly all the transformations to the barycentric speeds that can be derived from JPL or Swiss Ephemeris. The precision of daily motion is now better than 0.002" for all planets, and the computation is even a lot faster than it would have been from three positions. A position with speed takes in average only 1.66 times longer than one without speed, if a position from the original JPL or the compressed Swiss Ephemeris is computed.

### The Swiss Ephemeris compression mechanism

The idea behind our mechanism of ephemeris compression was developed by Dr. Peter Kammeyer of the U.S. Naval Observatory in 1987.

It works as follows: The ephemerides of the Moon and the inner planets require by far the greatest part of the storage. A more sophisticated mechanism is required for these than for the outer planets. Instead of the positions, we store the differences between JPL and the mean orbits of the analytical theory VSOP87. These differences are a lot smaller than the position values, wherefore they require less storage. They are stored in Chebyshew polynomials covering a period of an anomalistic cycle. (By the way, this is the reason, why our compressed ephemeris does not cover the time range of the full JPL ephemeris. The first ephemeris file begins on the date on which the last of the inner planets (including Mars) passes its first perihelion after the start date of the JPL ephemeris.)

With the outer planets from Jupiter through Pluto, we use a simpler mechanism. We rotate the positions provided by the JPL ephemeris to the mean plane of the planet. This has the advantage that only two coordinates have high values, whereas the third one becomes very small. The data are stored in Chebyshew polynomials that cover a period of 4000 days each. (This is the reason, why the compressed ephemeris stops before the end date of the JPL ephemeris.)

