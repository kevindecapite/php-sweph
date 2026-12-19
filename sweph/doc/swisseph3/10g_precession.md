
## G. Ayanamshas and precession

*(Moved from section 2.8, 25-nov-26.)*

### Ayanamshas with different precession rates

Some Hindu astrologers use ayanamshas based on a special precession rate which is different from the modern precession algorithm used by the Swiss Ephemeris. Usually, it is the precession rate used by the inventor of these ayanamshas. They should be aware, however, that this approach makes only sense if the tropical ephemeris they use is based on exactly the same precession model. It is wrong to assume that tropical ephemerides are an absolute datum.

Modern ephemerides are generated relative to the *sidereal* reference frame ICRF (International Celestial Reference Frame), which is close to the mean equinox on 1 Jan. 2000, 12:00 TT. These *sidereal* "raw" ephemerides are transformed into *tropical* ephemerides using a modern precession model. There are several such models. Precession IAU 1976 (Lieske) is still used by JPL Horizons. The current standard model recommended by the IAU is IAU 2006 (Capitaine). The Swiss Ephemeris currently uses the precession model Vondrák (2011), which is particularly good for very-long-term ephemerides. It follows that tropical ephemerides will be different depending on the precession model that is used to generate them. The differences will be extremely small for planetary positions in current decades and centuries, but will grow considerably for remote epochs. It also follows that *if sidereal positions are calculated using a precession model different from the one that was used to create the tropical ephemerides, this is an inconsistent approach*. *In principle, the same precession model should be used for ayanamsha as was used for the creation of the underlying tropical ephemeris.*

Now, we have the following problem: Some ayanamshas were defined at a time when a different precession model was in use, either the precession model of Simon Newcomb (1895) or the precession model IAU 1976. Using different precession models, we will have differences in all the three, tropical planetary positions, sidereal ephemeris positions, and ayanamsha values. Let us study these differences in a table that shows all the three for an ayanamsha that has its zero date on the equinox of the year 291 CE, on 21 March jul., 6:03 TT. (V stands for precession Vondrák; N for precession Newcomb):

| Year | diff. trop. long. Sun (prec V-N) in " | diff. ayanamsha (prec V-N) in " | diff. sid. long. Sun (prec V-N) in " | diff. sid. long. Sun minus 17.650216" |
|-----:|-----:|-----:|-----:|-----:|
| -3000 | 81.648098 | 64.059809 | 17.588289 | -0.061927 |
| -2500 | 77.891205 | 60.280286 | 17.610918 | -0.039297 |
| -2000 | 67.756729 | 50.128935 | 17.627794 | -0.022422 |
| -1500 | 55.131415 | 37.492205 | 17.639210 | -0.011006 |
| -1000 | 42.521677 | 24.875658 | 17.646019 | -0.004197 |
| -500 | 31.328666 | 13.679394 | 17.649271 | -0.000944 |
| 0 | 22.109197 | 4.458959 | 17.650238 | 0.000022 |
| equ. 291 | 17.650216 | 0.000000 | 17.650216 | 0.000000 |
| 500 | 14.821773 | -2.828337 | 17.650110 | -0.000106 |
| 1000 | 9.060393 | -8.589402 | 17.649795 | -0.000421 |
| 1500 | 4.277578 | -13.372189 | 17.649767 | -0.000449 |
| 1600 | 3.393108 | -14.256697 | 17.649806 | -0.000410 |
| 1700 | 2.525093 | -15.124766 | 17.649859 | -0.000357 |
| 1800 | 1.671280 | -15.978645 | 17.649925 | -0.000291 |
| 1900 | 0.829937 | -16.820066 | 17.650003 | -0.000213 |
| 2000 | 0.000011 | -17.650081 | 17.650093 | -0.000123 |
| 2100 | -0.818850 | -18.469044 | 17.650194 | -0.000022 |
| 2200 | -1.626143 | -19.276451 | 17.650307 | 0.000091 |
| 2300 | -2.420577 | -20.071012 | 17.650435 | 0.000219 |
| 2400 | -3.199913 | -20.850493 | 17.650580 | 0.000364 |
| 2500 | -3.960945 | -21.611692 | 17.650747 | 0.000531 |
| 3000 | -7.300452 | -24.952670 | 17.652218 | 0.002002 |
| 3500 | -9.010479 | -26.666760 | 17.656281 | 0.006065 |
| 4000 | -7.165941 | -24.832623 | 17.666682 | 0.016466 |

As can be seen, the choice of precession model has a noticeable impact on tropical ephemerides and the ayanamsha value. However, the difference in sidereal ephemerides remains almost constant for the whole period considered.

Now, let us assume this ayanamsha was introduced at a time when Newcomb precession was used, but we use tropical positions based on the modern precession model by Vondrak. *If we still want to keep the sidereal ephemerides unchanged*, the above table shows that we need not necessarily use the old precession model of Newcomb; instead, we can use modern precession Vondrák instead, but have to subtract a constant value of 17.65022\". The sidereal ephemeris will then remain identical, but the tropical ephemeris and the ayanamsha will change. Here, we must understand that the ayanamsha should not be taken as an absolute value, it should only indicate the difference between our tropical and our sidereal ephemeris. With a future update of the precession model in the Swiss Ephemeris, the tropical ephemeris and ayanamsha will change, but the sidereal ephemeris will not, because the ayanamsha value will be adjusted automatically.

Let us also study an explicit comparison of tropical and sidereal positions of the Sun based on both precession models Vondrák (V) and Newcomb (N) and also using the above-mentioned correction to the ayanamsha:

| Epoch | Prec. | tropical Sun | sidereal Sun | ayanamsha |
|------|:---:|-----:|-----:|-----:|
| -1000 | V | 271°14'15.75001 | 289°05'52.63883 | 342°08'23.11118 |
| -1000 | N | 271°14'58.27229 | 289°05'52.63457 | 342°09'05.63773 |
| eq291 | V | 359°59'42.34978 | 0°00'00.00000 | 359°59'42.34978 |
| eq291 | N | 0°00'00.00000 | 0°00'00.00000 | 0°00'00.00000 |
| 1900 | V | 280°08'54.75103 | 257°46'10.69049 | 22°22'44.06054 |
| 1900 | N | 280°08'55.58096 | 257°46'10.69027 | 22°22'44.89070 |
| 2000 | V | 279°51'44.39186 | 256°05'12.79708 | 23°46'31.59478 |
| 2000 | N | 279°51'44.39187 | 256°05'12.79695 | 23°46'31.59492 |

As can be seen, the tropical positions of the Sun and the ayanamshas, resulting from the two different precession models, are identical only at the initial epoch of the JPL ephemeris, on 1 Jan. 2000, whereas at other epochs they are different from each other. On the other hand, the sidereal positions of the Sun are practically identical at all times, independently of the precession model chosen.

Unfortunately, this makes the search for the "correct ayanamsha" even more confused than many believe. Sidereal astrologers use to ask the question whether Lahiri or Krishnamurti or whatever ayanamsha should be used, and they believe that the ayanamsha can be defined by some fixed value at some initial epoch. However, this is not correct. The start value or start date of an ayanamsha, as well as its value on any other date, depend on the precession model inherent in the tropical ephemeris used. This fact is usually forgotten.

Note, however, that this correction method is not used with all ayanamshas. The above example uses the equinox of the year 291 as zero ayanamsha date, which is actually the initial date of the Krishnamurti/Senthilathiban ayanamsha. In reality, the described correction method is not applied here. The ayanamsha is calculated using the current precession model of the Swiss Ephemeris (Vondrak 2011) without any correction. Sidereal ephemerides will be allowed to change whenever the precession model will be updated.

Nor should the correction be done with the definition of Lahiri ayanamsha as given by Lahiri himself in the preface of the 1980 edition of his "Indian ephemeris", where zero ayanamsha is defined as the mean Sun on the equinox in the year 285. When the Swiss Ephemeris updates the precession model, then the zero ayanamsha date will have to be corrected, and the ayanamsha calculation will also be done using the new precession model without any correction. This will have some impact on sidereal ephemerides, however an unavoidable one.

Moreover, a correction is not required with True Chitra Paksha ayanamsha and some other ayanamshas where the ayanamsha is based on the real position of a fixed star. When the Swiss Ephemeris updates the precession model, this will have practically no impact on the sidereal ephemerides or ayanamsha.

On the other hand, with the other definition of Lahiri ayanamsha as used by *Indian Astronomical Ephemeris*, a correction will be required because the definition is not based on some astronomical object or event, but on an arbitrary value at an arbitrary epoch, based on the precession model IAU 1976. A small correction will therefore be required to the ayanamsha in order to provide identical sidereal positions while using our standard precession model Vondrák 2011.

For each ayanamsha, a decision has to be taken individually what kind of approach is required.

We hope that the Swiss Ephemeris, from version 2.09 on, handles this correctly, and the user should not have to worry about precession models. One should be aware, however, that the values given for some ayanamshas will be different from those given in older literature. The reason is that the older literature defines the ayanamsha value based on a different tropical ephemeris (and precession model) than the Swiss Ephemeris.

The following ayanamshas have been corrected since version 2.09 by the following values:

| No. | Ayanamsha | Correction | Precession model |
|---:|------|-----:|------|
| 0 | Fagan-Bradley | 0.41256" | Newcomb |
| 1 | Lahiri | -0.13036" | IAU 1976 |
| 3 | Raman | 0.82800" | Newcomb |
| 5 | Krishnamurti | 0.82800" | Newcomb |
| 43 | Lahiri (1967) | 0.82800" | Newcomb (new ayanamsha!) |

### On which ecliptic is the ayanamsha measured?

1\. The traditional algorithm (implemented in Swiss Ephemeris as default mode)

As has been stated, sidereal planetary positions are computed from the following equation:

sidereal_position = tropical_position -- ayanamsha,

The ayanamsha of a given date t is computed from an initial value of the ayanamsha at some initial date (e.g. t0 = 1 Jan 1900) and the speed of the vernal point, the so-called precession rate:

ayanamsha(t) = ayanamsha(t0) + precession(t-t0).

Unfortunately, this procedure is not really clean because the two formulae do not operate on exactly the same plane. It may work sufficiently well in an ordinary astrologer's practice. However, if very high accuracy is wanted over a long period of time, then this approach is too simplistic.

The precession of the equinox is not only a matter of ecliptical longitude, but a more complex phenomenon. It has two components:

a)  The soli-lunar precession: The combined gravitational pull of the Sun and the Moon on the equatorial bulge of the Earth causes the Earth axis to move very slowly, in the way of a spinning top. As a result of this movement, the vernal point moves around the ecliptic with a speed of about 50" per year. This cycle has a period of roughly 26000 years.

b)  The planetary precession: The Earth orbit itself is not fixed. The gravitational influence from the planets causes it to slowly change its orientation. As a result, the obliquity of the ecliptic currently decreases by 47" per century. This change also has some impact on the position of the vernal point. (Note, however, that relative to the ecliptic of a fixed date, the equator keeps an almost constant angle, with a change of only a couple of 0.06" cty-2.)

Because the ecliptic plane is not fixed, it is not fully correct to subtract an ayanamsha from the tropical position in order to get a sidereal position. Let us take, e.g., the Fagan/Bradley ayanamsha, which can be defined by:

ayanamsha = 24°02'31.36" + P(Je-Js),

where Js is the initial epoch or start date of the ayanamsha, in our case 1 Jan. 1950, and Je is the "end date" for which the ayanamsha is to be calculated.

24°02'31.36" is the value of the ayanamsha on the initial date Js = 1 Jan 1950. It is obviously measured on the ecliptic of Js itself. P(Je-Js) is the distance of the vernal point at the end epoch Je from the position of the vernal point on the start epoch Js = 1 Jan 1950. Again, this distance is measured on the ecliptic of Js.

Now, the value of ayanamsha is subtracted from a planetary position which is referred to the ecliptic of the epoch Je, (not Js!). This approach is not really correct. The error may be very small, but the ecliptic of Js and the ecliptic of Je are not exactly in the same plane.

Precession polynomials found in astronomical literature are also relative to Js. E.g. Indian Astronomical Ephemeris 1989 (IAE 1989), p. 525, gives the following formula:

P~N~ = (5029.0966 + 2.22226 \* T-0.000042 \* T^2^) \* t + (1.11161 - 0.000127 \* T) \* t^2^ - 0.000113 \* t^3^\
t= (Je - Js) / 36525 ; T= (Js-2451545) / 36525

If the start date Js is J2000 (i.e. 1 Jan. 2000, 12:00 TT), then the formula can also be written simpler:

P~N~ = 5029.0966 \* t + 1.11161 \* t^2^ - 0.000113\*t^3^

According to IAE 1989, the resulting value PN is "referred to the fixed ecliptic and equinox of Js". Thus, in a really correct calculation this value should not be applied to a planetary or star position relative to the ecliptic and equinox of Je. However, this is exactly what is done when sidereal ephemerides are calculated from tropical ones.

As a result, an object that does not move relative to a fixed sidereal reference frame, still has an apparent motion relative a sidereal zodiac. If we compute its precise tropical position for several dates and then subtract the Fagan/Bradley or Lahiri ayanamsha for the same dates in order to get its sidereal position, then these positions will all be slightly different. This difference can be considerable over long periods of time. Let us give two examples to illustrate this phenomenon.

Long-term ephemeris of some fictitious star near the ecliptic that has no proper motion (small change in longitude):

| **Date** | **Longitude**   | **Latitude**   |
|----------|-----------------|----------------|
| -12000   | 335°16\'55.2211 | 0°55\'48.9448  |
| -11000   | 335°16\'54.9139 | 0°47\'55.3635  |
| -10000   | 335°16\'46.5976 | 0°40\'31.4551  |
| -9000    | 335°16\'32.6822 | 0°33\'40.6511  |
| -8000    | 335°16\'16.2249 | 0°27\'23.8494  |
| -7000    | 335°16\'00.1841 | 0°21\'41.0200  |
| -6000    | 335°15\'46.8390 | 0°16\'32.9298  |
| -5000    | 335°15\'37.4554 | 0°12\'01.7396  |
| -4000    | 335°15\'32.2252 | 0°08\'10.3657  |
| -3000    | 335°15\'30.4535 | 0°05\'01.3407  |
| -2000    | 335°15\'30.9235 | 0°02\'35.9871  |
| -1000    | 335°15\'32.3268 | 0°00\'54.2786  |
| 0        | 335°15\'33.6425 | -0°00\'04.7450 |
| 1000     | 335°15\'34.3645 | -0°00\'22.4060 |
| 2000     | 335°15\'34.5249 | -0°00\'00.0196 |
| 3000     | 335°15\'34.5216 | 0°01\'01.1573  |

Long-term ephemeris of some fictitious star with high ecliptic latitude and no proper motion (bigger change in longitude value):

| **Date** | **Longitude**  | **Latitude**   |
|----------|----------------|----------------|
| -12000   | 25°48\'34.9812 | 58°55\'17.4484 |
| -11000   | 25°33\'30.5709 | 58°53\'56.6536 |
| -10000   | 25°18\'18.1058 | 58°53\'20.5302 |
| -9000    | 25°03\'09.2517 | 58°53\'26.8693 |
| -8000    | 24°48\'12.6320 | 58°54\'12.3747 |
| -7000    | 24°33\'33.6267 | 58°55\'34.7330 |
| -6000    | 24°19\'16.3325 | 58°57\'33.3978 |
| -5000    | 24°05\'25.4844 | 59°00\'08.8842 |
| -4000    | 23°52\'06.9457 | 59°03\'21.4346 |
| -3000    | 23°39\'26.8689 | 59°07\'10.0515 |
| -2000    | 23°27\'30.5098 | 59°11\'32.3495 |
| -1000    | 23°16\'21.6081 | 59°16\'25.0618 |
| 0        | 23°06\'02.6324 | 59°21\'44.7241 |
| 1000     | 22°56\'35.5649 | 59°27\'28.1195 |
| 2000     | 22°48\'02.6254 | 59°33\'32.3371 |
| 3000     | 22°40\'26.4786 | 59°39\'54.5816 |

Exactly the same kind of thing happens to sidereal planetary positions if one calculates them in the traditional way. They are actually given relative to a moving reference frame. The "fixed zodiac" is not really fixed. When observed over long periods of time in quick motion, it seems to wobble.

The wobbling of the ecliptic plane also influences ayanamshas that are referred to the nodes of the galactic equator with the ecliptic.

2\. Consistent ayanamsha relative to the ecliptic of date (implemented in Swiss Ephemeris \>=2.09 as an option)

As described above, the traditional approach is to calculate the ayanamsha relative to the ecliptic of Js and then apply this value to tropical positions relative to the eclipitic of Je. This procedure is obviously inconsistent.

A possible consistent solution would be to calculate the precession and ayanamsha relative to the eclipitic of the end epoch Je rather than to the ecliptic of the start epoch Js. Then this value would be subtracted from tropical planetary or star positions on epoch Je. Although the wobbling effect still remains, and positions of a fixed object will have slightly different positions at different date, this procedure is at least consistent in itself.

The following table shows the differences of solar positions gained in this way from solar positions gained in the traditional (inconsistent) way based on Lahiri ayanamsha. The solar positions are always calculated form 1 January in the Gregorian year.

| Year | Diff. (") | Year | Diff. (") | Year | Diff. (") | Year | Diff. (") |
|-----:|-----------:|-----:|-----------:|-----:|-----------:|-----:|-----------:|
| -3000 | -9.633 | 1000 | -0.334 | 1960 | 0.000 | 2200 | -0.015 |
| -2500 | -8.472 | 1500 | -0.067 | 1980 | 0.000 | 2300 | -0.029 |
| -2000 | -7.049 | 1600 | -0.040 | 2000 | -0.000 | 2400 | -0.046 |
| -1500 | -5.528 | 1700 | -0.020 | 2020 | -0.001 | 2500 | -0.066 |
| -1000 | -4.052 | 1800 | -0.007 | 2040 | -0.002 | 3000 | -0.190 |
| -500 | -2.735 | 1900 | -0.001 | 2060 | -0.003 | 3500 | -0.304 |
| 0 | -1.656 | 1920 | -0.000 | 2080 | -0.004 | 4000 | -0.357 |
| 500 | -0.854 | 1940 | 0.000 | 2100 | -0.005 |  |  |

Note that the differences are around a millisecond of arc or below for current decades, but greater than an arc second 2000 years ago.

However, if the reference epoch is in the remote past, e.g. when ayanamsha is calculated from a zero ayanamsha epoch on the equinox 285 CE, then the differences are near zero only near that epoch, but amount to 0.65" in 2020:

| Year | Diff. (") | Year | Diff. (") | Year | Diff. (") | Year | Diff. (") |
|-----:|-----------:|-----:|-----------:|-----:|-----------:|-----:|-----------:|
| -3000 | -4.209 | 1000 | -0.161 | 1960 | -0.623 | 2200 | -0.727 |
| -2500 | -3.250 | 1500 | -0.395 | 1980 | -0.633 | 2300 | -0.765 |
| -2000 | -2.279 | 1600 | -0.446 | 2000 | -0.642 | 2400 | -0.799 |
| -1500 | -1.408 | 1700 | -0.496 | 2020 | -0.651 | 2500 | -0.828 |
| -1000 | -0.720 | 1800 | -0.546 | 2040 | -0.660 | 3000 | -0.895 |
| -500 | -0.258 | 1900 | -0.595 | 2060 | -0.669 | 3500 | -0.810 |
| 0 | -0.032 | 1920 | -0.604 | 2080 | -0.677 | 4000 | -0.572 |
| 500 | -0.016 | 1940 | -0.614 | 2100 | -0.686 |  |  |

3\. Projection onto the ecliptic of t0 (implemented in Swiss Ephemeris as an option)

The opposite solution, which would also be consistent, would be to project the planetary positions of end date Je onto the ecliptic of the start date of the ayanamsha JS using a correct coordinate transformation. E.g., for the Fagan/Bradley ayanamsha, this would be the mean ecliptic of 1950; for the Lahiri ayanamsha, the mean ecliptic of 21 March 1956.

If we follow this method, the wobbling effect described above under (1) (traditional ayanamsha method) will not occur, and an object that has no proper motion will keep its position forever.

The differences from the traditional method look quite similar to method 2 above, where the calculation is consistently done relative to the ecliptic of date:

| Year | Diff. (") | Year | Diff. (") | Year | Diff. (") | Year | Diff. (") |
|-----:|-----------:|-----:|-----------:|-----:|-----------:|-----:|-----------:|
| -3000 | -9.522 | 1000 | -0.337 | 1960 | 0.000 | 2200 | -0.008 |
| -2500 | -9.089 | 1500 | -0.058 | 1980 | 0.000 | 2300 | -0.014 |
| -2000 | -7.970 | 1600 | -0.033 | 2000 | -0.000 | 2400 | -0.019 |
| -1500 | -6.402 | 1700 | -0.016 | 2020 | -0.001 | 2500 | -0.024 |
| -1000 | -4.763 | 1800 | -0.005 | 2040 | -0.001 | 3000 | 0.030 |
| -500 | -3.207 | 1900 | -0.000 | 2060 | -0.002 | 3500 | 0.318 |
| 0 | -1.897 | 1920 | -0.000 | 2080 | -0.003 | 4000 | 0.967 |
| 500 | -0.939 | 1940 | 0.000 | 2100 | -0.004 |  |  |

A comparison of the two consistent methods 2 and 3 provides the following differences, which are considerably smaller:

| Year | Diff. (") | Year | Diff. (") | Year | Diff. (") | Year | Diff. (") |
|-----:|-----------:|-----:|-----------:|-----:|-----------:|-----:|-----------:|
| -3000 | -0.111 | 1000 | 0.003 | 1960 | 0.000 | 2200 | -0.006 |
| -2500 | 0.617 | 1500 | -0.009 | 1980 | 0.000 | 2300 | -0.015 |
| -2000 | 0.921 | 1600 | -0.006 | 2000 | 0.000 | 2400 | -0.027 |
| -1500 | 0.874 | 1700 | -0.004 | 2020 | -0.000 | 2500 | -0.042 |
| -1000 | 0.711 | 1800 | -0.002 | 2040 | -0.001 | 3000 | -0.219 |
| -500 | 0.472 | 1900 | -0.000 | 2060 | -0.001 | 3500 | -0.621 |
| 0 | 0.241 | 1920 | 0.000 | 2080 | -0.001 | 4000 | -1.324 |
| 500 | 0.084 | 1940 | 0.000 | 2100 | -0.002 |  |  |

A philosophical side note: This method is geometrically more correct than the traditional one, but still has a problem. For, if we want to refer everything to the ecliptic of some initial date t0, we will have to choose that date very carefully. Its ecliptic ought to be of "cosmic" importance. The ecliptic of 1950 or the one of 1900 or 1956 (Lahiri) are obviously meaningless and not suitable as a reference plane. So, how about some historical date on which the tropical and the sidereal zero point coincided? Although this may be considered as a kind of cosmic anniversary (the ancient Indians and Sassanians did so), the ecliptic plane of that time does not have an "eternal" value. E.g., it is different from the ecliptic plane of the previous anniversary around the year 26000 BCE, and it is also different from the ecliptic plane of the next cosmic anniversary around the year 26000 CE.

Thus, it may be wiser to use method 2, i.e. a consistent ayanamsha calculation on the ecliptic of date.

Method 3 can also be used for computations of the following kind:

c)  Astronomers may want to calculate positions referred to a standard equinox like J2000, B1950, or B1900, or to any other equinox.

d)  Astrologers may be interested in the calculation of precession-corrected transits. See explanations in the next chapter.

e)  The algorithm can be applied to any user-defined sidereal mode, if the ecliptic of its reference date is considered to be astrologically significant.

f)  The algorithm makes the problems of the traditional method visible. It shows the dimensions of the inherent inaccuracy of the traditional method. (Calculate some star position using the traditional method and compare it to the same star's position if calculated using this method.)

For the planets and for centuries close to t0, the difference from the traditional procedure will be only a few arc seconds in longitude. Note that the Sun will have an ecliptical latitude of several arc minutes after a few centuries.

For the lunar nodes, the procedure is as follows:

Because the lunar nodes have to do with eclipses, they are actually points on the ecliptic of date, i.e. on the tropical zodiac. Therefore, we first compute the nodes as points on the ecliptic of date and then project them onto the sidereal zodiac. This procedure is very close to the traditional method of computing sidereal positions (a matter of arc seconds). However, the nodes will have a latitude of a couple of arc minutes.

For the axes and houses, we compute the points where the horizon or the house lines intersect with the sidereal plane of the zodiac, not with the ecliptic of date. Here, there are greater deviations from the traditional procedure. If t is 2000 years from t0, the difference between the ascendant positions might well be 1/2 degree.

4\. Fixed-star-bound ecliptic (implemented in Swiss Ephemeris for some selected stars)

One can use a stellar object as an anchor for the sidereal zodiac and make sure that a particular stellar object is always at a certain position on the ecliptic of date. E.g. one might want to have Spica always at 0 Libra or the Galactic Center always at 0 Sagittarius. There is nothing against this method from a geometrical point of view. But it must be noted that this system is not really fixed either, because it is still based on the true ecliptic of date, which is actually moving. Moreover, the fixed stars that are used as anchor stars have a small proper motion, as well. Thus, if Spica is assumed as a fixed point, then its proper motion, its aberration, its gravitational deflection, and its parallax will necessarily affect the position and motion of all other stars (in addition to their own proper motion, aberration, etc.). Note, the Galactic Centre (Sgr A\*) is not really fixed either, but has a small apparent motion that reflects the motion of the Sun around it.

This solution has been implemented for the following stars and fixed positions:

-   Spica/Citra at 180° ("True Chitra Paksha Ayanamsha")

-   Revati (zeta Piscium) at 359°50'

-   Pushya (Asellus Australis) at 106° (PVR Narasimha Rao)

-   Mula (lambda Scorpionis) at 240° (Chandra Hari)

-   Galactic centre at 0° Sagittarius

-   Galactic centre at 0° Capricorn (David Cochrane)

-   Galactic centre at golden section between 0° Sco and 0° Aqu (R. Gil Brand)

-   Polar longitude of galactic centre in the middle of nakshatra Mula (E. Wilhelm)

With Swiss Ephemeris versions before 2.05, the apparent position of the star relative to the mean ecliptic plane of date was used as the reference point of the zodiac. E.g. with the True Chitra ayanamsha, the star Chitra/Spica had the apparent position 180° exactly. However, the true position was slightly different. Since version 2.05, the star is always exactly at 180°, not only its apparent, but also its true position.

5\. Galactic-equator-based ayanamshas (implemented in Swiss Ephemeris)

Some ayanamshas are based on the galactic node, i.e. the intersection of the galactic equator with the mean ecliptic of date. These ayanamshas include:

-   Galactic equator (IAU 1958)

-   Galactic equator true/modern

-   Galactic equator in middle of Mula

(Note, the Mardyks ayanamsha, although derived from the galactic equator, does not work like this. It is calculated using the method described above under 1).)

The galactic node is calculated from the true position of the galactic pole, not the apparent one. As a result, if the position of the galactic pole is calculated using the ayanamsha that has the galactic node at 0° Sagittarius, then the true position of the pole is exactly at sidereal 150°, but its apparent position is slightly different from that.

Here again, it must be stated that the ecliptic plane used is the true ecliptic of date, which is moving, with the only difference that the initial point is defined by the intersection of the ecliptic with the galactic equator.

6\. The long-term mean Earth-Sun plane (not implemented in Swiss Ephemeris)

To avoid the problem of choice of a reference ecliptic, one could use a kind of "average ecliptic". The mechanism of the planetary precession mentioned above works in a similar way as the mechanism of the luni-solar precession. The motion of the Earth orbit can be compared to a spinning top, with the Earth mass equally distributed around the whole orbit. The other planets, especially Venus and Jupiter, cause it to move around an average position. But unfortunately, this "long-term mean Earth-Sun plane" is not really stable either, and therefore not suitable as a fixed reference frame.

The period of this cycle is about 75000 years. The angle between the long-term mean plane and the ecliptic of date is currently about 1°33', but it varies considerably. (This cycle must not be confused with the period between two maxima of the ecliptic obliquity, which is about 40000 years and often mentioned in the context of planetary precession. This is the time it takes the vernal point to return to the node of the ecliptic (its rotation point), and therefore the oscillation period of the ecliptic obliquity.)

7\. The solar system rotation plane (implemented in Swiss Ephemeris as an option)

The solar system as a whole has a rotation axis, too, and its equator is quite close to the ecliptic, with an inclination of 1°34'44" against the ecliptic of the year 2000. This plane is extremely stable and perhaps the only convincing candidate for a fixed zodiac plane.

This method avoids the problem of method 3). No particular ecliptic has to be chosen as a reference plane. The only remaining problem is the choice of the zero point.

It does not make much sense to use this algorithm for predefined sidereal modes. One can use it for user-defined ayanamshas.

