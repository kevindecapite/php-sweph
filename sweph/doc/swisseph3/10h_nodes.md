
## H. Lunar and planetary nodes and apsides: background

*(Moved from section 2.2, 25-nov-26.)*

### Mean Lunar Node and Mean Lunar Apogee (Lilith, Black Moon in astrology)

JPL ephemerides do not include a mean lunar node or mean lunar apsis (perigee/apogee). We therefore have to derive them from different sources.

Our mean node and mean apogee are computed from Moshier\'s lunar routine, which is an adjustment of the ELP2000-85 lunar theory to the JPL ephemeris on the interval from 3000 BCE to 3000 CE. Its deviation from the mean node of ELP2000-85 is 0 for J2000 and remains below 20 arc seconds for the whole period. With the apogee, the deviation reaches 3 arc minutes at 3000 BCE.

We use the Moshier mean node for the whole time range of DE441, i.e. for -13000 to +17000, but add corrections that make it lie in the middle of the monthly oscillations of the osculating node. The same method is used for a lunar mean apsis consistent with DE441. The estimated precision of both mean elements is 1 arcsec in the remote past and future. (If SE is run with DE431, the node and apsis are corrected with values consistent with DE431.)

The Swiss Ephemeris apogee differs from the ephemeris given by Joëlle de Gravelaine in her book *Lilith, der schwarze Mond* (Astrodata 1990) by several arc minutes. The mean apogee (or perigee) moves along the mean lunar orbit which has an inclination of 5 degrees. Therefore, it has to be projected on the ecliptic. As a result of this projection, we also provide an ecliptic latitude of the apogee, which will be of importance if declinations are used.

There may be still another problem. The \'first\' focal point does not coincide with the geocenter but with the barycenter of the Earth-Moon-system. The difference is about 4700 km. If one took this into account, it would result in a monthly oscillation of the Black Moon. If one defines the Black Moon as the apogee, this oscillation would be about +/- 40 arc minutes. If one defines it as the second focus, the effect is a lot greater: +/- 6 degrees. However, we have neglected this effect.

\[added by Alois 7-feb-2005, arising out of a discussion with Juan Revilla\] The concept of \'mean lunar orbit\' means that short term. e.g. monthly, fluctuations must not be taken into account. In the temporal average, the EMB coincides with the geocenter. Therefore, when mean elements are computed, it is correct only to consider the geocenter, not the Earth-Moon Barycenter.

Computing topocentric positions of mean elements is meaningless and should not be done.

Notes on astrological terminology

Astrological Lilith or the Dark Moon is either the apogee ("aphelion") of the lunar orbital ellipse or, according to some, its empty focal point. Seen from the geocenter, this makes no difference. Both of them are located in exactly the same direction. However, the definition chosen makes a difference for topocentric ephemerides.

The opposite point of the apogee, the lunar perigee or orbital point closest to the Earth, is also known as Priapus among astrologers. However, if Lilith is understood as the second focal point, an opposite point makes no sense, of course.

Originally, the term "Dark Moon" stood for a hypothetical second body that was believed to move around the Earth. Amongst astrologers, there are still ephemerides circulating for such a body, but modern celestial mechanics clearly exclude the possibility of an object with the alleged characteristics. Later, the term "Dark Moon" was used for the lunar apogee.

### The True Node

The \'true\' lunar node is usually considered the osculating node element of the momentary lunar orbit. I.e., the nodes are the points where the osculating ellipse of the lunar orbit intersects the plane of the ecliptic.

The nodes are considered important in astrology because they are connected with eclipses. They are the meeting points of the Sun and the Moon. From this point of view, a more correct definition may be: *The axis of the lunar nodes is the intersection line of the momentary orbital plane of the Moon and the momentary orbital plane of the ecliptic*.

There is a minor problem: Because of the monthly motion of the Earth around the Earth-Moon barycenter, the Sun is not exactly on the ecliptic but has a latitude, which, however, is always below an arc second. Therefore, the momentary plane of the Sun\'s motion is not identical with the ecliptic. If the momentary plane of the Sun were used instead of the ecliptic, the position of the true node would result different by several arc seconds. However, the Swiss Ephemeris ignores this "effect" with the true lunar node.

The advantage of the \'true\' nodes against the mean ones is that when the Moon is in exact conjunction with them, it actually has a zero latitude. This is not the case with the mean nodes.

In the strict sense of the word, even the \"true\" nodes are true only twice a month, viz. at the times when the Moon crosses the ecliptic. Positions given for the times in between those two points are based on the idea that celestial orbits can be approximated by momentary elliptical elements or great circles or orbital planes. The monthly oscillation of the node is explained by the strong perturbation of the lunar orbit by the Sun. A different approach for the "true" node that would make sense, would be to interpolate between the true node passages. The monthly oscillation of the node would be suppressed: The maximum deviation from the conventional "true" node would be about 20 arc minutes.

The true lunar node can be computed both either from the compressed or from the original JPL ephemeris.

JPL-derived node -- node based on our compressed ephemeris \~ 0.1 arc second.

A distance of the true node from the earth center can be calculated on the basis of the osculating ellipse of date.

Small discontinuities in ephemeris of true node and apogee based on compressed file

If our compressed lunar ephemeris in files sepl\*.se3 (or semo\*.se1 in SE 2) are used, then small discontinuities occur every 27.55 days at the segment boundaries of the compressed lunar orbit. The errors are very small, but can be inconvenient if a smooth function is required for the osculating node and apogee. This problem cannot be fixed easily. It does not occur if an original JPL ephemeris is used.

### The Osculating Apogee (astrological True Lilith or True Dark Moon)

The position of a \'true Lilith\' is given in the New International Ephemerides (NIE, Editions St. Michel) and in Francis Santoni's *Ephemerides de la lune noire vraie 1910-2010* (Editions St. Michel, 1993). Both ephemerides coincide precisely.

The relation of this point to the mean apogee is not exactly of the same kind as the relation between the true node and the mean node. Like the \'true\' node, it can be considered as an osculating orbital element of the lunar motion. However, there is an important difference: The apogee contains the concept of the ellipse, whereas the node can be defined without the concept of an orbital ellipse. As has been shown above, the node can be derived from orbital planes or great circles, which is not possible with the apogee. Now, ellipses are good as a description of planetary orbits because planetary orbits are close to a two-body problem. However, they are not good for the lunar orbit, which is strongly perturbed by the gravity of the Sun (three-body problem). *The lunar orbit is far from being an ellipse!*

The osculating apogee is \'true\' twice a month: when it is in exact conjunction with the Moon, the Moon is most distant from the Earth; and when it is in exact opposition to the Moon, the Moon is closest to the Earth. The motion in between those two points, is an oscillation with the period of a month. This oscillation is largely an artifact caused by the reduction of the Moon's orbit to a two-body problem. The amplitude of the oscillation of the *osculating* apogee around the mean apogee is +/- 30 degrees, while the *actual* apogee\'s deviation from the mean one never exceeds 5 degrees.

There is a small difference between the NIE\'s \'true Lilith\' and our osculating apogee, which results from an inaccuracy in NIE. The error reaches 20 arc minutes. According to Santoni, the point was calculated using \'les 58 premiers termes correctifs au perigée moyen\' published by Chapront and Chapront-Touzé. And he adds: "Nous constatons que même en utilisant ces 58 termes correctifs, l\'erreur peut atteindre 0,5d!" (p. 13) We avoid this error, computing the orbital elements from the position and speed vectors of the Moon. (By the way, there is also an error of +/- 1 arc minute in NIE\'s true node. The reason is probably the same.)

The osculating apogee can be computed both either from the compressed or from the original JPL ephemeris.

JPL-derived apogee -- apogee based on our compressed ephemeris \~ 0.9 arc second

There are small discontinuities in ephemeris of true node and apogee based on compressed file. See the remarks in "The True Node" above.

### The Interpolated or Natural Apogee and Perigee (astrological Lilith and Priapus)

As has been stated above, the osculating lunar apogee (so-called 'true Lilith') is a mathematical construct which assumes that the motion of the Moon is a two-body problem. This solution is obviously too simplistic. Although Kepler ellipses are a good means to describe planetary orbits, they fail with the orbit of the Moon, which is strongly perturbed by the gravitational pull of the Sun. This solar perturbation results in gigantic monthly oscillations in the ephemeris of the osculating apsides (the amplitude is 30 degrees). These oscillations have to be considered an *artifact* of the insufficient model. They do not really show a motion of the apsides.

There have been several other attempts to solve the problem of a \'true\' apogee. They are listed in Santoni\'s *Ephemerides de la lune noire vraie* mentioned above. With all of them, a value is added to the mean apogee depending on the angular distance of the Sun from the mean apogee. There is something to this idea. The actual apogees that take place once a month differ from the mean apogee by never more than 5 degrees and seem to move along a regular curve that is a function of the elongation of the mean apogee.

However, this curve does not have exactly the shape of a sine, contrary to what is assumed by all of those correction tables. And most of them have an amplitude of more than 10 degrees, which is a lot too high. The most realistic solution so far was the one proposed by Henry Gouchon in *Dictionnaire Astrologique*, Paris 1992, which is based on an amplitude of 5 degrees.

A more sensible solution seems to be an interpolation between the real passages of the Moon through its apogees and perigees. It turns out that the motions of the lunar perigee and apogee form curves of different quality and the two points are usually not in opposition to each other. They are more or less opposite points only at times when the Sun is in conjunction with one of them or at an angle of 90° from them. The amplitude of their oscillation about the mean position is 5 degrees for the apogee and 25 degrees for the perigee.

In the German astrology magazine *Meridian* 1/95, Dieter Koch has published a table that allows the user to calculate such more realistic apogees and perigees of the Moon. (Unfortunately, "Meridian" confused the labels of the columns of the apogee and the perigee.)

This solution has been called the \"*interpolated*\" or \"realistic\" apogee and perigee by Dieter Koch in his publications. Juan Revilla prefers to call them the \"*natural*\" apogee and perigee. Today, Dieter Koch would prefer the designation \"natural\". The designation \"interpolated\" is misleading, because it associates something that astrologers used to do every day in old days, when they still used to work with printed ephemerides and house tables.

Unfortunately, conventional interpolation algorithms do not work well here. The supporting points are too far apart in order to provide a good interpolation, the error estimation is greater than 1 degree for the perigee. Therefore, Dieter chose a different solution. He derived the \"interpolation\" from the analytical lunar theory which we have in the form of Moshier\'s lunar ephemeris.

Literature (in German):

-   Dieter Koch, \"Was ist Lilith und welche Ephemeride ist richtig\", Meridian 1/95

-   Dieter Koch and Bernhard Rindgen, \"Lilith und Priapus\", Frankfurt/Main, 2000.

-   Juan Revilla, \"The Astronomical Variants of the Lunar Apogee - Black Moon\".

    <https://web.archive.org/web/20210827191115/https://www.expreso.co.cr/centaurs/blackmoon/barycentric.html> retrieved in web archive on 6 April 2026

### Planetary Nodes and Apsides

Differences between the Swiss Ephemeris and other ephemerides of the osculating nodes and apsides of the planets are most likely due to different planetary ephemerides being used for their calculation. Small differences in the planetary ephemerides lead to greater differences in nodes and apsides.

Definitions of the nodes

The lunar nodes are defined by the intersection axis of the lunar orbital plane with the plane of the ecliptic. At the lunar nodes, the Moon crosses the plane of the ecliptic, and its ecliptic latitude changes sign. There are similar nodes for the planets, but their definition is more difficult or complicated. Planetary nodes can be defined in the following ways:

-   1\) They can be understood as an axis defined by the intersection line of two orbital planes. E.g., the nodes of Mars are defined by the intersection line of the orbital plane of Mars with the plane of the ecliptic (or the orbital plane of the Earth).

However, as Michael Erlewine points out in his elaborate web page on this topic\
(<https://medium.com/@MichaelErlewine/interface-planetary-nodes-963cc571e454>, retrieved 6 April 2026), planetary nodes could be defined for any couple of planets. E.g. there is also an intersection line for the two orbital planes of Mars and Saturn. Such non-ecliptic nodes have not been implemented in the Swiss Ephemeris.

Because such lines are, in principle, infinite, the heliocentric and the geocentric positions of the planetary nodes will be the same. There are astrologers that use such heliocentric planetary nodes in geocentric charts.

The ascending and the descending node will, in this case, be in precise opposition.

-   2\) There is a second definition that leads to different geocentric ephemerides. The planetary nodes can be understood, not as an infinite axis, but as the two points at which a planetary orbit intersects with the ecliptic plane.

For the lunar nodes and heliocentric planetary nodes, this definition makes no difference from the definition 1). However, it does make a difference for geocentric planetary nodes, where the nodal points on the planet's orbit are transformed to the geocenter. The two points will not be in opposition, or they will only roughly be so with the outer planets. The advantage of these nodes is that when a planet is in conjunction with its node, then its ecliptic latitude will be zero. This is not true when a planet is in geocentric conjunction with its heliocentric node. (And neither is it always true for inner the planets Mercury and Venus.)

There is another possibility, not implemented in the Swiss ephemeris: E.g., instead of considering the points of the Mars orbit that are located in the ecliptic plane, one might consider the points of the Earth's orbit that are located in the orbital plane of Mars. If one takes these points geocentrically, the ascending and the descending node will always form an approximate square. This possibility has not been implemented in the Swiss Ephemeris.

-   3\) Third, the planetary nodes could be defined as the intersection points of the plane defined by their momentary geocentric position and motion with the plane of the ecliptic. Here again, the ecliptic latitude would change sign at the moment when the planet is in conjunction with one of its nodes. This possibility has not been implemented in the Swiss Ephemeris.

Possible definitions for apsides and focal points

The lunar apsides - the lunar apogee and lunar perigee - have already been discussed further above. Similar points exist for the planets, as well, and they have been considered by astrologers. Also, as with the lunar apsides, there is a similar disagreement:

One may consider either the planetary *apsides*, i.e. the two points on a planetary orbit that are closest to the Sun and most distant from the Sun, resp. The former point is called the "*perihelion*" and the latter one the "*aphelion*". For a geocentric chart, these points could be transformed from the heliocenter to the geocenter.

However, Bernard Fitzwalter and Raymond Henry prefer to use the second focal points of the planetary orbits. And they call them the "black stars" or the "black Suns of the planets". The heliocentric positions of these points are identical to the heliocentric positions of the aphelia, but geocentric positions are not identical, because the focal points are much closer to the Sun than the aphelia. Most of them are even inside the Earth orbit.

The Swiss Ephemeris supports both points of view, the perihelion-aphelion pairs as well as the focal points.

Special case: the Earth

The Earth is a special case. Instead of the motion of the Earth herself, the heliocentric motion of the Earth-Moon-Barycenter (EMB) is used to determine the osculating perihelion.

There is no node of the Earth orbit itself.

There is an axis around which the Earth\'s orbital plane slowly rotates due to planetary precession. The position points of this axis are not calculated by the Swiss Ephemeris.

Special case: the Sun

In addition to the Earth (EMB) apsides, our software computes so-to-say \"apsides\" of the solar orbit around the Earth, i.e. points on the orbit of the Sun where it is closest to and where it is farthest from the Earth. These points form an opposition and are used by some astrologers, e.g. by the Dutch astrologer George Bode or the Swiss astrologer Liduina Schmed. The \"perigee\", located at about 13 Capricorn, is called the \"Black Sun\", the other one, in Cancer, is called the \"Diamond\".

Mean and osculating positions

There are serious problems about the ephemerides of planetary nodes and apsides. There are mean ones and osculating ones. Both are well-defined points in astronomy, but this does not necessarily mean that these definitions make sense for astrology. Mean points, on the one hand, are not true, i.e. if a planet is in precise conjunction with its mean node, this does not mean it is crossing the ecliptic plane exactly at that moment. Osculating points, on the other hand, are based on the idealization of the planetary motions as two-body problems, where the gravity of the Sun and a single planet is considered and all other influences neglected. There are no planetary nodes or apsides, at least today, that really deserve the label \"true\".

Mean positions

Mean nodes and apsides can be computed for the Moon, the Earth and the planets Mercury -- Neptune. They are taken from the planetary theory VSOP87. The Swiss Ephemeris *cannot* calculate mean nodes and apsides for Pluto and the asteroids, because there is no planetary theory for them.

Although NASA has published mean elements for the planets Mercury -- Pluto based on the JPL ephemeris DE200, we do not use them. Their validity is limited to a 250 year period, because only linear rates are given, and because they are not based on a planetary theory.

<https://web.archive.org/web/20060105122500/http://ssd.jpl.nasa.gov/elem_planets.html> (retrieved in web archive 6 April 2026), \"mean orbit solutions from a 250 yr. least squares fit of the DE 200 planetary ephemeris to a Keplerian orbit where each element is allowed to vary linearly with time")

The differences between the DE200 and the VSOP87 mean elements are considerable, though:

|         | **Node** | **Perihelion** |           |
|---------|----------|----------------|-----------|
| Mercury | 3"       | 4"             |           |
| Venus   | 3"       | 107"           |           |
| Earth   | \-       | 35"            |           |
| Mars    | 74"      | 4"             |           |
| Jupiter | 330"     | 1850"          |           |
| Saturn  | 178"     | 1530"          |           |
| Uranus  | 806"     | 6540"          |           |
| Neptune | 225"     | 11600"         | (>3 deg!) |

Osculating nodes and apsides

Nodes and apsides can also be derived from the osculating orbital elements of a body, the parameters that define an ideal unperturbed elliptic (two-body) orbit for a given time. Celestial bodies would follow such orbits *if perturbations were to cease suddenly or if there were only two bodies (the Sun and the planet) involved in the motion and the motion were an ideal ellipse*. This ideal assumption makes it obvious that it would be misleading to call such nodes or apsides \"true\". It is more appropriate to call them \"osculating\". Osculating nodes and apsides are \"true\" only at the precise moments, when the body passes through them, but for the times in between, they are a mere mathematical construct, nothing to do with the nature of an orbit.

We tried to solve the problem by *interpolating* between actual passages of the planets through their nodes and apsides. However, this method works only with Mercury. With all other planets, the supporting points are too far apart as to allow a sensible interpolation.

There is another problem about heliocentric ellipses. E.g. Neptune\'s orbit has often two perihelia and two aphelia (i. e. minima and maxima in heliocentric distance) within one revolution. As a result, there is a wild oscillation of the osculating or \"true\" perihelion (and aphelion), which is not due to a transformation of the orbital ellipse but rather due to the deviation of the heliocentric orbit from an elliptic shape. Neptune's orbit cannot be adequately represented by a heliocentric ellipse.

In actuality, Neptune's orbit is not heliocentric at all. The double perihelia and aphelia are an effect of the motion of the Sun about the solar system barycenter. This motion is a lot faster than the motion of Neptune, and Neptune cannot \"react\" to such fast displacements of the Sun. As a result, Neptune seems to move around the barycenter (or a mean Sun) rather than around the real Sun. In fact, Neptune\'s orbit around the barycenter is therefore closer to an ellipse than his orbit around the Sun. The same is also true, though less obvious, for Saturn, Uranus and Pluto, but not for Jupiter and the inner planets.

This fundamental problem about osculating ellipses of planetary orbits does of course not only affect the apsides but also the nodes.

As a solution, it seems reasonable to compute the osculating elements of slow planets from their barycentric motions rather than from their heliocentric motions. This procedure makes sense especially for Neptune, but also for all planets beyond Jupiter. It is always closer to the mean apsides and nodes for planets that such points are defined for. For Pluto and all trans-Saturnian asteroids, this solution may be used as a substitute for \"mean\" nodes and apsides. Note, however, that there are considerable differences between barycentric osculating and mean nodes and apsides for Saturn, Uranus, and Neptune. (A few degrees! But heliocentric osculating nodes and apsides are worse.)

Anyway, neither the heliocentric nor the barycentric ellipse is a perfect representation of the nature of a planetary orbit. So, astrologers should not expect anything very reliable here either!

