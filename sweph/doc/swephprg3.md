::: {.cover}
**Programming interface to the**

[Swiss Ephemeris 3]{.cover-title}

Revision 17-dec-2026 11:00

Release 3.02.00

Developed by Dieter Koch and Alois Treindl
:::

Copyright **Astrodienst AG** 1997-2026.

This document describes the proprietary programmer\'s interface to the
Swiss Ephemeris library.

The Swiss Ephemeris is made available by its authors under a dual
licensing system. The software developer, who uses any part of Swiss
Ephemeris in his or her software, must choose between one of the two
license models, which are:

a\) GNU Affero General Public License (AGPL);

b\) Swiss Ephemeris Professional License.

The choice must be made before the software developer distributes
software containing parts of Swiss Ephemeris to others, and before any
public service using the developed software is activated.

If the developer chooses the AGPL software license, he or she must
fulfill the conditions of that license, which includes the obligation to
place his or her whole software project under the AGPL or a compatible
license. See

-   <https://www.gnu.org/licenses/agpl-3.0.html>.

If the developer chooses the Swiss Ephemeris Professional license, he
must follow the instructions as found in

-   <http://www.astro.com/swisseph/>

and purchase the Swiss Ephemeris Professional Edition from Astrodienst
and sign the corresponding license contract.

Contents

[1. The programming steps to get a planet's position
1](#the-programming-steps-to-get-a-planets-position)

[2. The ephemeris files and file-related functions
2](#the-ephemeris-files-and-file-related-functions)

[2.0. The ephemeris files 2](#the-ephemeris-files)

[2.1. swe_set_ephe_path() 4](#swe_set_ephe_path)

[2.2. swe_close() 4](#swe_close)

[2.3. swe_set_jpl_file() 4](#swe_set_jpl_file)

[2.4. swe_version() 5](#swe_version)

[2.5. swe_get_library_path() 5](#swe_get_library_path)

[2.6. swe_get_current_file_data() 5](#swe_get_current_file_data)

[3. Planetary Positions: The functions [swe_calc_ut()]{.fn}, [swe_calc()]{.fn}, and
[swe_calc_pctr()]{.fn}
6](#planetary-positions-the-functions-swe_calc_ut-swe_calc-and-swe_calc_pctr)

[3.1. The call parameters 6](#the-call-parameters)

[3.2. Bodies (int ipl) 7](#bodies-int-ipl)

[3.2.1. Additional Asteroids, Comets, Interstellar Objects
8](#additional-asteroids-comets-interstellar-objects)

[3.2.2. Planetary moons and body centers
9](#planetary-moons-and-body-centers)

[3.2.3. Fictitious planets 10](#fictitious-planets)

[3.2.4. Obliquity and nutation 12](#obliquity-and-nutation)

[3.3. Options chosen by flag bits (long `iflag`)
12](#options-chosen-by-flag-bits-long-iflag)

[3.3.1. The use of flag bits 12](#the-use-of-flag-bits)

[3.3.2. Ephemeris flags 13](#ephemeris-flags)

[3.3.3. Speed flag 13](#speed-flag)

[3.3.4. Coordinate systems, degrees and radians
13](#coordinate-systems-degrees-and-radians)

[3.3.5. Specialties (going beyond common interest)
14](#specialties-going-beyond-common-interest)

[3.4. Position and Speed (double `xx[6]`)
15](#position-and-speed-double-xx6)

[3.5. Error handling and return values
15](#error-handling-and-return-values)

[4. Functions to find crossings of planets over positions
16](#functions-to-find-crossings-of-planets-over-positions)

[5. The function [swe_get_planet_name()]{.fn}
18](#the-function-swe_get_planet_name)

[6. Fixed stars functions 18](#fixed-stars-functions)

[6.1. Different functions for calculating fixed star positions
18](#different-functions-for-calculating-fixed-star-positions)

[6.2. [swe_fixstar2_ut()]{.fn}, [swe_fixstar2()]{.fn}, [swe_fixstar_ut()]{.fn}, [swe_fixstar()]{.fn}
19](#swe_fixstar2_ut-swe_fixstar2-swe_fixstar_ut-swe_fixstar)

[6.3. [swe_fixstar2_mag()]{.fn}, [swe_fixstar_mag()]{.fn}
21](#swe_fixstar2_mag-swe_fixstar_mag)

[7. Apsides and nodes, Kepler elements and orbital periods
22](#apsides-and-nodes-kepler-elements-and-orbital-periods)

[7.1. [swe_nod_aps_ut()]{.fn} and [swe_nod_aps()]{.fn}
22](#swe_nod_aps_ut-and-swe_nod_aps)

[7.2. [swe_get_orbital_elements()]{.fn} (Kepler elements and orbital data)
22](#swe_get_orbital_elements-kepler-elements-and-orbital-data)

[7.3. [swe_orbit_max_min_true_distance()]{.fn}
24](#swe_orbit_max_min_true_distance)

[8. Eclipses, risings, settings, meridian transits, planetary phenomena
24](#eclipses-risings-settings-meridian-transits-planetary-phenomena)

[8.1. Example of a typical eclipse calculation
25](#example-of-a-typical-eclipse-calculation)

[8.2. swe_sol_eclipse_when_loc() 25](#swe_sol_eclipse_when_loc)

[8.3. swe_sol_eclipse_when_glob() 26](#swe_sol_eclipse_when_glob)

[8.4. swe_sol_eclipse_how () 27](#swe_sol_eclipse_how)

[8.5. swe_sol_eclipse_where () 28](#swe_sol_eclipse_where)

[8.6. swe_lun_occult_when_loc() 29](#swe_lun_occult_when_loc)

[8.7. swe_lun_occult_when_glob() 30](#swe_lun_occult_when_glob)

[8.8. swe_lun_occult_where () 31](#swe_lun_occult_where)

[8.9. swe_lun_eclipse_when_loc () 32](#swe_lun_eclipse_when_loc)

[8.10. swe_lun_eclipse_when () 33](#swe_lun_eclipse_when)

[8.11. swe_lun_eclipse_how () 34](#swe_lun_eclipse_how)

[8.12. [swe_rise_trans()]{.fn} and [swe_rise_trans_true_hor()]{.fn} (risings,
settings, meridian transits)
34](#swe_rise_trans-and-swe_rise_trans_true_hor-risings-settings-meridian-transits)

[8.12.1. Sunrise in Astronomy and in Hindu Astrology
36](#sunrise-in-astronomy-and-in-hindu-astrology)

[8.13. [swe_pheno_ut()]{.fn} and [swe_pheno()]{.fn}, planetary phenomena
37](#swe_pheno_ut-and-swe_pheno-planetary-phenomena)

[8.14. [swe_azalt()]{.fn}, horizontal coordinates, azimuth, altitude
38](#swe_azalt-horizontal-coordinates-azimuth-altitude)

[8.15. swe_azalt_rev() 39](#swe_azalt_rev)

[8.16. [swe_refrac()]{.fn}, [swe_refrac_extended()]{.fn}, refraction
39](#swe_refrac-swe_refrac_extended-refraction)

[8.17. Heliacal risings etc.: [swe_heliacal_ut()]{.fn}
40](#heliacal-risings-etc.-swe_heliacal_ut)

[8.18. Magnitude limit for visibility: [swe_vis_limit_mag()]{.fn}
42](#magnitude-limit-for-visibility-swe_vis_limit_mag)

[8.19. Heliacal details: [swe_heliacal_pheno_ut()]{.fn}
42](#heliacal-details-swe_heliacal_pheno_ut)

[9. Date and time conversion functions
43](#date-and-time-conversion-functions)

[9.1. Calendar date and Julian day: [swe_julday()]{.fn}, [swe_date_conversion()]{.fn},
/[swe_revjul()]{.fn}
43](#calendar-date-and-julian-day-swe_julday-swe_date_conversion-swe_revjul)

[9.2. UTC and Julian day: [swe_utc_time_zone()]{.fn}, [swe_utc_to_jd()]{.fn},
[swe_jdet_to_utc()]{.fn}, [swe_jdut1_to_utc()]{.fn}
44](#utc-and-julian-day-swe_utc_time_zone-swe_utc_to_jd-swe_jdet_to_utc-swe_jdut1_to_utc)

[9.3. Handling of future leap seconds and the file [seleapsec.txt]{.file}
46](#handling-of-future-leap-seconds-and-the-file-seleapsec.txt)

[9.4. Mean solar time versus True solar time: [swe_time_equ()]{.fn},
[swe_lmt_to_lat()]{.fn}, [swe_lat_to_lmt()]{.fn}
46](#mean-solar-time-versus-true-solar-time-swe_time_equ-swe_lmt_to_lat-swe_lat_to_lmt)

[9.5. A note on year numbering 47](#a-note-on-year-numbering)

[10. Delta T-related functions 47](#delta-t-related-functions)

[10.1. swe_deltat_ex() 48](#swe_deltat_ex)

[10.2. swe_deltat() 48](#swe_deltat)

[10.3. [swe_set_tid_acc()]{.fn}, [swe_get_tid_acc()]{.fn}
48](#swe_set_tid_acc-swe_get_tid_acc)

[10.4. swe_set_delta_t\_userdef() 49](#swe_set_delta_t_userdef)

[10.5. Future updates of Delta T and the file swe_deltat.txt
49](#future-updates-of-delta-t-and-the-file-swe_deltat.txt)

[11. The function [swe_set_topo()]{.fn} for topocentric planet positions
49](#the-function-swe_set_topo-for-topocentric-planet-positions)

[12. Sidereal mode functions 50](#sidereal-mode-functions)

[12.1. swe_set_sid_mode() 50](#swe_set_sid_mode)

[12.2. [swe_get_ayanamsa_ex_ut()]{.fn}, [swe_get_ayanamsa_ex()]{.fn},
[swe_get_ayanamsa_ut()]{.fn} and [swe_get_ayanamsa()]{.fn}
54](#swe_get_ayanamsa_ex_ut-swe_get_ayanamsa_ex-swe_get_ayanamsa_ut-and-swe_get_ayanamsa)

[13. The Ephemeris file related functions (moved to 2.)
55](#the-ephemeris-file-related-functions-moved-to-2.)

[14. The sign of geographical longitudes in SE functions
55](#the-sign-of-geographical-longitudes-in-se-functions)

[14.1. Geographic versus geocentric latitude
55](#geographic-versus-geocentric-latitude)

[15. House cusp calculation 56](#house-cusp-calculation)

[15.1. swe_house_name() 56](#swe_house_name)

[15.2. swe_houses() 56](#swe_houses)

[15.3. [swe_houses_armc()]{.fn} and [swe_houses_armc_ex2()]{.fn}
56](#swe_houses_armc-and-swe_houses_armc_ex2)

[15.4. [swe_houses_ex()]{.fn} and [swe_houses_ex2()]{.fn}
57](#swe_houses_ex-and-swe_houses_ex2)

[16. House position of a planet: [swe_house_pos()]{.fn}
60](#house-position-of-a-planet-swe_house_pos)

[16.1. Calculating the Gauquelin sector position of a planet with
[swe_house_pos()]{.fn} or [swe_gauquelin_sector()]{.fn}
61](#calculating-the-gauquelin-sector-position-of-a-planet-with-swe_house_pos-or-swe_gauquelin_sector)

[17. Sidereal time with [swe_sidtime()]{.fn} and [swe_sidtime0()]{.fn}
62](#sidereal-time-with-swe_sidtime-and-swe_sidtime0)

[18. Summary of SWISSEPH functions 62](#summary-of-swisseph-functions)

[18.1. Calculation of planets and stars
62](#calculation-of-planets-and-stars)

[18.1.1. Planets, moon, asteroids, lunar nodes, apogees, fictitious
bodies
62](#planets-moon-asteroids-lunar-nodes-apogees-fictitious-bodies)

[18.1.2. Fixed stars 63](#fixed-stars)

[18.1.3. Set the geographic location for topocentric planet computation
64](#set-the-geographic-location-for-topocentric-planet-computation)

[18.1.4. Set the sidereal mode and get ayanamsha values
64](#set-the-sidereal-mode-and-get-ayanamsha-values)

[18.2. Eclipses and planetary phenomena
65](#eclipses-and-planetary-phenomena)

[18.2.1. Find the next eclipse for a given geographic position
65](#find-the-next-eclipse-for-a-given-geographic-position)

[18.2.2. Find the next eclipse globally
65](#find-the-next-eclipse-globally)

[18.2.3. Compute the attributes of a solar eclipse for a given `tjd`,
geographic long., latit. and height
65](#compute-the-attributes-of-a-solar-eclipse-for-a-given-tjd-geographic-long.-latit.-and-height)

[18.2.4. Find out the geographic position where a central eclipse is
central or a non-central one maximal
65](#find-out-the-geographic-position-where-a-central-eclipse-is-central-or-a-non-central-one-maximal)

[18.2.5. Find the next occultation of a body by the moon for a given
geographic position
66](#find-the-next-occultation-of-a-body-by-the-moon-for-a-given-geographic-position)

[18.2.6. Find the next occultation globally
66](#find-the-next-occultation-globally)

[18.2.7. Find the next lunar eclipse observable from a geographic
location
67](#find-the-next-lunar-eclipse-observable-from-a-geographic-location)

[18.2.8. Find the next lunar eclipse, global function
67](#find-the-next-lunar-eclipse-global-function)

[18.2.9. Compute the attributes of a lunar eclipse at a given time
67](#compute-the-attributes-of-a-lunar-eclipse-at-a-given-time)

[18.2.10. Compute risings, settings and meridian transits of a body
67](#compute-risings-settings-and-meridian-transits-of-a-body)

[18.2.11. Compute heliacal risings and settings and related phenomena
68](#compute-heliacal-risings-and-settings-and-related-phenomena)

[18.2.12. Compute planetary phenomena 69](#compute-planetary-phenomena)

[18.2.13. Compute azimuth/altitude from ecliptic or equator
69](#compute-azimuthaltitude-from-ecliptic-or-equator)

[18.2.14. Compute ecliptic or equatorial positions from azimuth/altitude
69](#compute-ecliptic-or-equatorial-positions-from-azimuthaltitude)

[18.2.15. Compute refracted altitude from true altitude or reverse
70](#compute-refracted-altitude-from-true-altitude-or-reverse)

[18.2.16. Compute Kepler orbital elements of a planet or asteroid
70](#compute-kepler-orbital-elements-of-a-planet-or-asteroid)

[18.2.17. Compute maximum/minimum/current distance of a planet or
asteroid
70](#compute-maximumminimumcurrent-distance-of-a-planet-or-asteroid)

[18.3. Date and time conversion 70](#date-and-time-conversion)

[18.3.1. Delta T from Julian day number
70](#delta-t-from-julian-day-number)

[18.3.2. Julian day number from year, month, day, hour, with check
whether date is legal
71](#julian-day-number-from-year-month-day-hour-with-check-whether-date-is-legal)

[18.3.3. Julian day number from year, month, day, hour
71](#julian-day-number-from-year-month-day-hour)

[18.3.4. Year, month, day, hour from Julian day number
71](#year-month-day-hour-from-julian-day-number)

[18.3.5. Local civil time to UTC and UTC to local civil time
71](#local-civil-time-to-utc-and-utc-to-local-civil-time)

[18.3.6. UTC to jd (TT and UT1) 72](#utc-to-jd-tt-and-ut1)

[18.3.7. TT (ET) to UTC 72](#tt-et-to-utc)

[18.3.8. UT1 to UTC 72](#ut1-to-utc)

[18.3.9. Get tidal acceleration used in [swe_deltat()]{.fn}
72](#get-tidal-acceleration-used-in-swe_deltat)

[18.3.10. Set tidal acceleration to be used in [swe_deltat()]{.fn}
72](#set-tidal-acceleration-to-be-used-in-swe_deltat)

[18.3.11. Equation of time 72](#equation-of-time)

[18.4. Initialization, setup, and closing functions
73](#initialization-setup-and-closing-functions)

[18.4.1. Set directory path of ephemeris files
73](#set-directory-path-of-ephemeris-files)

[18.5. House calculation 73](#house-calculation)

[18.5.1. Sidereal time 73](#sidereal-time)

[18.5.2. Name of a house method 73](#name-of-a-house-method)

[18.5.3. House cusps, ascendant and MC
74](#house-cusps-ascendant-and-mc)

[18.5.4. Extended house function; to compute tropical or sidereal
positions
74](#extended-house-function-to-compute-tropical-or-sidereal-positions)

[18.5.5. Get the house position of a celestial point
75](#get-the-house-position-of-a-celestial-point)

[18.5.6. Get the Gauquelin sector position for a body
75](#get-the-gauquelin-sector-position-for-a-body)

[18.6. Auxiliary functions 75](#auxiliary-functions)

[18.6.1. [swe_cotrans()]{.fn}: coordinate transformation, from ecliptic to
equator or vice-versa
75](#swe_cotrans-coordinate-transformation-from-ecliptic-to-equator-or-vice-versa)

[18.6.2. [swe_cotrans_sp()]{.fn}: coordinate transformation of position and
speed, from ecliptic to equator or vice-versa
76](#swe_cotrans_sp-coordinate-transformation-of-position-and-speed-from-ecliptic-to-equator-or-vice-versa)

[18.6.3. [swe_get_planet_name()]{.fn}: get the name of a planet
76](#swe_get_planet_name-get-the-name-of-a-planet)

[18.6.4. [swe_degnorm()]{.fn}: normalize degrees to the range 0 \... 360
76](#swe_degnorm-normalize-degrees-to-the-range-0-...-360)

[18.6.5. [swe_radnorm()]{.fn}: normalize radians to the range 0 \... 2 PI
76](#swe_radnorm-normalize-radians-to-the-range-0-...-2-pi)

[18.6.6. [swe_deg_midp()]{.fn}, [swe_rad_midp()]{.fn}: midpoint of two angles
76](#swe_deg_midp-swe_rad_midp-midpoint-of-two-angles)

[18.6.7. [swe_difrad2n()]{.fn}: distance in radians
76](#swe_difrad2n-distance-in-radians)

[18.6.8. [swe_split_deg()]{.fn}: split degrees to sign/nakshatra, degrees,
minutes, seconds of arc
76](#swe_split_deg-split-degrees-to-signnakshatra-degrees-minutes-seconds-of-arc)

[18.7. Other functions that may be useful
77](#other-functions-that-may-be-useful)

[18.8. Contexts (since 3.01.00) 77](#contexts-since-3.01.00)

[18.7.1. Normalize argument into interval \[0..DEG360\]
77](#normalize-argument-into-interval-0..deg360)

[18.7.2. Distance in centisecs `p1` - p2 normalized to \[0..360\]
77](#distance-in-centisecs-p1---p2-normalized-to-0..360)

[18.7.3. Distance in degrees 77](#distance-in-degrees)

[18.7.4. Distance in centisecs `p1` - p2 normalized to \[-180..180\]
77](#distance-in-centisecs-p1---p2-normalized-to--180..180)

[18.7.5. Distance in degrees 77](#distance-in-degrees-1)

[18.7.6. Round second, but at 29.5959 always down
77](#round-second-but-at-29.5959-always-down)

[18.7.7. Double to long with rounding, no overflow check
77](#double-to-long-with-rounding-no-overflow-check)

[18.7.8. Day of week 77](#day-of-week)

[18.7.9. Centiseconds -\> time string 78](#centiseconds---time-string)

[18.7.10. Centiseconds -\> longitude or latitude string
78](#centiseconds---longitude-or-latitude-string)

[18.7.11. Centiseconds -\> degrees string
78](#centiseconds---degrees-string)

[19. The SWISSEPH DLLs 78](#the-swisseph-dlls)

[20. Contexts: several independent states (since 3.01.00)
78](#contexts-several-independent-states-since-3.01.00)

[20.1. swe_ctx_new(), swe_ctx_free(), swe_ctx_close()
78](#swe_ctx_new-swe_ctx_free-swe_ctx_close)

[20.2. Functions with and without context
78](#functions-with-and-without-context)

[20.3. Rules 78](#rules)

[20.4. Example: swectx.c 78](#example-swectx.c)

[21. Using the Swiss Ephemeris with Perl
78](#using-the-swiss-ephemeris-with-perl)

[22. The C sample program for Windows (chapter removed)
78](#the-c-sample-program-for-windows-chapter-removed)

[23. The source code distribution 79](#the-source-code-distribution)

[24. The PLACALC compatibility API (chapter removed)
80](#the-placalc-compatibility-api-chapter-removed)

[25. Documentation files 80](#documentation-files)

[26. Swisseph with different hardware and compilers (chapter removed)
80](#swisseph-with-different-hardware-and-compilers-chapter-removed)

[27. Debugging and Tracing Swisseph 80](#debugging-and-tracing-swisseph)

[28. Updates 80](#updates)

[28.1. Updates of documentation 80](#updates-of-documentation)

[28.2. Release History 82](#release-history)

[28.3. Changes from version 3.01.00 to version 3.02.00
84](#changes-from-version-3.01.00-to-version-3.02.00)

[28.4. Changes from version 3.01.00 to version 3.01.01
84](#changes-from-version-3.01.00-to-version-3.01.01)

[28.5. Changes from version 3.00.01 to version 3.01.00
84](#changes-from-version-3.00.01-to-version-3.01.00)

[28.6. Changes from version 3.00.00 to version 3.00.01
84](#changes-from-version-3.00.00-to-version-3.00.01)

[28.7. Changes from version 2.10.03 to version 3.00.00
84](#changes-from-version-2.10.03-to-version-3.00.00)

[28.8. Changes from version 2.10.03 to version 2.10.04
85](#changes-from-version-2.10.03-to-version-2.10.04)

[28.9. Changes from version 2.10.02 to 2.10.03
86](#changes-from-version-2.10.02-to-2.10.03)

[28.10. Changes from version 2.10.01 to 2.10.02
86](#changes-from-version-2.10.01-to-2.10.02)

[28.11. Changes from version 2.10 to 2.10.01
86](#changes-from-version-2.10-to-2.10.01)

[28.12. Changes from version 2.09.03 to 2.10
86](#changes-from-version-2.09.03-to-2.10)

[28.13. Changes from version 2.09.02 to 2.09.03
86](#changes-from-version-2.09.02-to-2.09.03)

[28.14. Changes from version 2.09.01 to 2.09.02
86](#changes-from-version-2.09.01-to-2.09.02)

[28.15. Changes from version 2.09 to 2.09.01
87](#changes-from-version-2.09-to-2.09.01)

[28.16. Changes from version 2.08 to 2.09
87](#changes-from-version-2.08-to-2.09)

[28.17. Changes from version 2.07.01 to 2.08
89](#changes-from-version-2.07.01-to-2.08)

[28.18. Changes from version 2.07 to 2.07.01
90](#changes-from-version-2.07-to-2.07.01)

[28.19. Changes from version 2.06 to 2.07
90](#changes-from-version-2.06-to-2.07)

[28.20. Changes from version 2.05.01 to 2.06
91](#changes-from-version-2.05.01-to-2.06)

[28.21. Changes from version 2.05 to 2.05.01
93](#changes-from-version-2.05-to-2.05.01)

[28.22. Changes from version 2.04 to 2.05
93](#changes-from-version-2.04-to-2.05)

[28.23. Changes from version 2.03 to 2.04
95](#changes-from-version-2.03-to-2.04)

[28.24. Changes from version 2.02.01 to 2.03
95](#changes-from-version-2.02.01-to-2.03)

[28.25. Changes from version 2.02 to 2.02.01
96](#changes-from-version-2.02-to-2.02.01)

[28.26. Changes from version 2.01 to 2.02
96](#changes-from-version-2.01-to-2.02)

[28.27. Changes from version 2.00 to 2.01
97](#changes-from-version-2.00-to-2.01)

[28.28. Changes from version 1.80 to 2.00
99](#changes-from-version-1.80-to-2.00)

[28.29. Changes from version 1.79 to 1.80
99](#changes-from-version-1.79-to-1.80)

[28.30. Changes from version 1.78 to 1.79
100](#changes-from-version-1.78-to-1.79)

[28.31. Changes from version 1.77 to 1.78
100](#changes-from-version-1.77-to-1.78)

[28.32. Changes from version 1.76 to 1.77
101](#changes-from-version-1.76-to-1.77)

[28.33. Changes from version 1.75 to 1.76
103](#changes-from-version-1.75-to-1.76)

[28.34. Changes from version 1.74 to version 1.75
103](#changes-from-version-1.74-to-version-1.75)

[28.35. Changes from version 1.73 to version 1.74
103](#changes-from-version-1.73-to-version-1.74)

[28.36. Changes from version 1.72 to version 1.73
103](#changes-from-version-1.72-to-version-1.73)

[28.37. Changes from version 1.71 to version 1.72
103](#changes-from-version-1.71-to-version-1.72)

[28.38. Changes from version 1.70.03 to version 1.71
104](#changes-from-version-1.70.03-to-version-1.71)

[28.39. Changes from version 1.70.02 to version 1.70.03
104](#changes-from-version-1.70.02-to-version-1.70.03)

[28.40. Changes from version 1.70.01 to version 1.70.02
104](#changes-from-version-1.70.01-to-version-1.70.02)

[28.41. Changes from version 1.70.00 to version 1.70.01
104](#changes-from-version-1.70.00-to-version-1.70.01)

[28.42. Changes from version 1.67 to version 1.70
104](#changes-from-version-1.67-to-version-1.70)

[28.43. Changes from version 1.66 to version 1.67
107](#changes-from-version-1.66-to-version-1.67)

[28.44. Changes from version 1.65 to version 1.66
107](#changes-from-version-1.65-to-version-1.66)

[28.45. Changes from version 1.64.01 to version 1.65.00
107](#changes-from-version-1.64.01-to-version-1.65.00)

[28.46. Changes from version 1.64 to version 1.64.01
107](#changes-from-version-1.64-to-version-1.64.01)

[28.47. Changes from version 1.63 to version 1.64
107](#changes-from-version-1.63-to-version-1.64)

[28.48. Changes from version 1.62 to version 1.63
108](#changes-from-version-1.62-to-version-1.63)

[28.49. Changes from version 1.61.03 to version 1.62
108](#changes-from-version-1.61.03-to-version-1.62)

[28.50. Changes from version 1.61 to 1.61.01
109](#changes-from-version-1.61-to-1.61.01)

[28.51. Changes from version 1.60 to 1.61
109](#changes-from-version-1.60-to-1.61)

[28.52. Changes from version 1.51 to 1.60
109](#changes-from-version-1.51-to-1.60)

[28.53. Changes from version 1.50 to 1.51
109](#changes-from-version-1.50-to-1.51)

[28.54. Changes from version 1.40 to 1.50
110](#changes-from-version-1.40-to-1.50)

[28.55. Changes from version 1.31 to 1.40
110](#changes-from-version-1.31-to-1.40)

[28.56. Changes from version 1.30 to 1.31
110](#changes-from-version-1.30-to-1.31)

[28.57. Changes from version 1.27 to 1.30
110](#changes-from-version-1.27-to-1.30)

[28.58. Changes from version 1.26 to 1.27
110](#changes-from-version-1.26-to-1.27)

[28.59. Changes from version 1.25 to 1.26
110](#changes-from-version-1.25-to-1.26)

[28.60. Changes from version 1.22 to 1.23
111](#changes-from-version-1.22-to-1.23)

[28.61. Changes from version 1.21 to 1.22
111](#changes-from-version-1.21-to-1.22)

[28.62. Changes from version 1.20 to 1.21
111](#changes-from-version-1.20-to-1.21)

[28.63. Changes from version 1.11 to 1.20
111](#changes-from-version-1.11-to-1.20)

[28.64. Changes from version 1.10 to 1.11
111](#changes-from-version-1.10-to-1.11)

[28.65. Changes from version 1.04 to 1.10
111](#changes-from-version-1.04-to-1.10)

[28.66. Changes from Version 1.03 to 1.04
112](#changes-from-version-1.03-to-1.04)

[28.67. Changes from Version 1.02 to 1.03
112](#changes-from-version-1.02-to-1.03)

[28.68. Changes from Version 1.01 to 1.02
112](#changes-from-version-1.01-to-1.02)

[28.69. Changes from Version 1.00 to 1.01
112](#changes-from-version-1.00-to-1.01)

[28.69.1. Sidereal time 112](#sidereal-time-1)

[28.69.2. Houses 112](#houses)

[28.69.3. Ecliptic obliquity and nutation
113](#ecliptic-obliquity-and-nutation)

[29. What is not contained in SE? 113](#what-is-not-contained-in-se)

[30. Index 114](#index)

[31. Appendix](#appendix)

[31.1. The file seorbel.txt](#the-file-seorbel.txt)

# 1 The programming steps to get a planet's position

[]{#Hlk477829414 .anchor}To compute a celestial body or point with SE,
you have to do the following steps (use [swetest.c]{.file} as an example). The
details of the functions will be explained in the following chapters.

1.  Set the directory path of the ephemeris files, e.g.:

```
swe_set_ephe_path("C:\\SWEPH\\EPHE");
```

2.  From the birth date, compute the Julian day number:

```
jul_day_UT = swe_julday(year, month, day, hour, gregflag);
```

3.  Compute a planet or other bodies:

```
ret_flag = swe_calc_ut(jul_day_UT, planet_no, flag, lon_lat_rad, err_msg);
```

or a fixed star:

```
ret_flag = swe_fixstar_ut(star_nam, jul_day_UT, flag, lon_lat_rad, err_msg);
```

4.  At the end of your computations close all files and free memory
    calling

    **[swe_close()]{.fn};**

Programs that need several settings at the same time, e.g. for several
observers, can use contexts (chapter 20). Programs without contexts need
no change and remain thread-safe.

Here is a miniature sample program, it is in the source distribution as
[swemini.c]{.file}:

```
#include "swephexp.h" /* this includes "sweodef.h" */
int main()
{
char *sp, sdate[AS_MAXCH], snam[40], serr[AS_MAXCH];
int jday = 1, jmon = 1, jyear = 2000;
double jut = 0.0;
double tjd_ut, te, x2[6];
long iflag, iflgret;
int p;
swe_set_ephe_path(NULL);
iflag = SEFLG_SPEED;
while (TRUE) {
printf("\nDate (d.m.y) ?");
gets(sdate);
/* stop if a period . is entered */
if (*sdate == '.')
return OK;
if (sscanf (sdate, "%d%*c%d%*c%d", &jday, &jmon, &jyear) < 1) exit(1);
/*
* we have day, month and year and convert to Julian day number
*/
tjd_ut = swe_julday(jyear, jmon, jday, jut, SE_GREG_CAL);
/*
* compute Ephemeris time from Universal time by adding delta_t
* not required for SE versions smaller than 1.60
*/
printf("date: %02d.%02d.%d at 0:00 Universal time\n", jday, jmon, jyear);
printf("planet \tlongitude\tlatitude\tdistance\tspeed long.\n");
/*
* a loop over all planets
*/
for (p = SE_SUN; p <= SE_CHIRON; p++) {
if (p == SE_EARTH) continue;
/*
* do the coordinate calculation for this planet p
*/
iflgret = swe_calc_ut(tjd_ut, p, iflag, x2, serr);
/* if there is a problem, a negative value is returned and an
* error message is given in serr.
*/
if (iflgret < 0)
printf("error: %s\n", serr);
/*
* get the name of the planet p
*/
swe_get_planet_name(p, snam);
/*
* print the coordinates
*/
printf("%10s\t%11.7f\t%10.7f\t%10.7f\t%10.7f\n",
snam, x2[0], x2[1], x2[2], x2[3]);
}
}
return OK;
}
```

# 2 The ephemeris files and file-related functions

## 2.1 The ephemeris files

The current version 3 (SE 3) has a *built-in ephemeris time range from
1200 CE to 2400 CE*. If you want to go beyond this and use the complete
time range of DE441 from 13000 BCE to 17000 CE, you need to install
all *ephemeris data files*. Otherwise, you do not need them.

Each Swiss Ephemeris data file covers a period of 600 years and includes
data for the planets, the Moon and the asteroids Ceres, Pallas, Juno,
Vesta, Chiron, and Pholus; there are 51 such files for the whole time
range of 30000 years.

The asteroids in these files have shorter time ranges: Ceres, Pallas,
Juno and Vesta from 2 January 7801 BCE (astronomical year -7800) to 1
January 8400 CE, Chiron from 675 CE to 4650 CE, Pholus from 2959 BCE
(astronomical year -2958) to 7309 CE. Outside these ranges [swe_calc()]{.fn}
returns an error.

The file names are as follows:

**Planetary file Time range (approximate)**

seplm132.se3 13000 BCE -- 12600 BCE

seplm126.se3 12600 BCE -- 12000 BCE

seplm120.se3 12000 BCE -- 11400 BCE

seplm114.se3 11400 BCE -- 10800 BCE

seplm108.se3 10800 BCE -- 10200 BCE

seplm102.se3 10200 BCE -- 9600 BCE

seplm96.se3 9600 BCE -- 9000 BCE

seplm90.se3 9000 BCE -- 8400 BCE

seplm84.se3 8400 BCE -- 7800 BCE

seplm78.se3 7800 BCE -- 7200 BCE

seplm72.se3 7200 BCE -- 6600 BCE

seplm66.se3 6600 BCE -- 6000 BCE

seplm60.se3 6000 BCE -- 5400 BCE

seplm54.se3 5400 BCE -- 4800 BCE

seplm48.se3 4800 BCE -- 4200 BCE

seplm42.se3 4200 BCE -- 3600 BCE

seplm36.se3 3600 BCE -- 3000 BCE

seplm30.se3 3000 BCE -- 2400 BCE

seplm24.se3 2400 BCE -- 1800 BCE

seplm18.se3 1800 BCE -- 1200 BCE

seplm12.se3 1200 BCE -- 600 BCE

seplm06.se3 600 BCE -- 0 BCE

sepl_00.se3 0 BCE -- 600 CE

sepl_06.se3 600 CE -- 1200 CE

sepl_12.se3 1200 CE -- 1800 CE

sepl_18.se3 1800 CE -- 2400 CE

sepl_24.se3 2400 CE -- 3000 CE

sepl_30.se3 3000 CE -- 3600 CE

sepl_36.se3 3600 CE -- 4200 CE

sepl_42.se3 4200 CE -- 4800 CE

sepl_48.se3 4800 CE -- 5400 CE

sepl_54.se3 5400 CE -- 6000 CE

sepl_60.se3 6000 CE -- 6600 CE

sepl_66.se3 6600 CE -- 7200 CE

sepl_72.se3 7200 CE -- 7800 CE

sepl_78.se3 7800 CE -- 8400 CE

sepl_84.se3 8400 CE -- 9000 CE

sepl_90.se3 9000 CE -- 9600 CE

sepl_96.se3 9600 CE -- 10200 CE

sepl_102.se3 10200 CE -- 10800 CE

sepl_108.se3 10800 CE -- 11400 CE

sepl_114.se3 11400 CE -- 12000 CE

sepl_120.se3 12000 CE -- 12600 CE

sepl_126.se3 12600 CE -- 13200 CE

sepl_132.se3 13200 CE -- 13800 CE

sepl_138.se3 13800 CE -- 14400 CE

sepl_144.se3 14400 CE -- 15000 CE

sepl_150.se3 15000 CE -- 15600 CE

sepl_156.se3 15600 CE -- 16200 CE

sepl_162.se3 16200 CE -- 16800 CE

These files all have the file suffix ".se3". Only ephemeris files for
single asteroids and planetary moons have the file suffix .se1. (See
chapter 2.3 on asteroid ephemerids further below.)

If you do not need any calculations before 1200 CE and after 2400 CE,
you need not install these files.

These compressed ephemerides reproduce JPL's original ephemeris DE441
on average within 0.2 mas (= 0.0002 arcsec); the largest deviations are
1.2 mas for the Sun and the planets and 1.7 mas for the Moon (see the
general documentation, "Precision of the compressed ephemeris"). All
files together are 124 MB.

If you want the full accuracy of the JPL ephemeris, you need to download
the 2.8 GB file [de441.eph]{.file}.

**Earlier versions of the Swiss Ephemeris versus Swiss Ephemeris 3.**

\(1\) Swiss Ephemeris 2 (up to 2.10.03) was based on the JPL Ephemeris
DE431, and SE 1 (before 2014) was based on DE406.

SE 2.10.04 and SE 3 (2026) are based on the JPL Ephemeris DE441.

\(2\) SE 2 and SE 1 had separate ephemeris files for the planets (e.g.,
sepl_18.se1), for the Moon (e.g., semo_18.se1), and for the main
asteroids (Ceres-Vesta, Chiron, Pholus, e.g., seas_18.se1). All of them
had the file name extension ".se1". SE3 has all these ephemerides in
only one file (e.g. sepl_18.se3), with the extension ".se3".

*SE3 does no longer understand those old files* (semo\*, seas\* and
sepl\*.se1), it requires the new ones, namely sepl\*.se3. Thus, if you
want to update your software to SE3, you have to get rid of the old
files and install the new ones. Old and new asteroid files (e.g.
se99999.se1) may be mixed.

\(3\) With SE 2, if you installed neither the \*.se1 ephemeris files nor
a JPL ephemeris file, then the software defaulted to a built-in
ephemeris by Stephen Moshier, which was derived from JPL ephemeris
DE406. It had an accuracy of a few arc seconds and had slow performance.
This ephemeris was limited to the time range 3000 BCE to 3000 CE.

SE 3 does not include the Moshier ephemeris anymore. Instead, it has
sepl_12.se3 and sepl_18.se3 as its built-in default ephemerides. If you
need only the time range 1200 CE to 2400 CE, you need not install any
ephemeris files.

## 2.2 swe_set_ephe_path()

[]{#Hlk477843944}This is the first function that should be called before any other
function of the Swiss Ephemeris. Even if you don't want to set an
ephemeris path and use the built-in ephemeris, it is nevertheless
recommended to call [swe_set_ephe_path]{.fn}(`NULL`), because this function
makes important initializations. If you don't do that, the Swiss
Ephemeris may work, but the results may be not 100% consistent.

If the environment variable `SE_EPHE_PATH` exists in the environment where
Swiss Ephemeris is used, its content is used to find the ephemeris
files. The variable can contain a directory name, or a list of directory
names separated by ; (semicolon) on Windows or : (colon) on Linux.

```
void swe_set_ephe_path(
  char *path);
```

Usually, an application will want to set its own ephemeris, e.g. as
follows:

```
swe_set_ephe_path("/sweph/ephe");
```

or

```
swe_set_ephe_path("C:\\SWEPH\\EPHE"); // on a Windows system
```

The argument can be a single directory name or a list of directories,
which are then searched in sequence. The argument of this call is
ignored if the environment variable `SE_EPHE_PATH` exists and is not
empty.\
If you want to make sure that your program overrides any environment
variable setting, you can use [putenv()]{.fn} to set it to an empty string.

[]{#Hlk477864058}If the path is longer than **256 bytes**, [swe_set_ephe_path()]{.fn} sets
the path \\SWEPH\\EPHE instead.

If no environment variable exists and [swe_set_ephe_path()]{.fn} is never
called, the built-in ephemeris path is used. On Windows it is
"\\sweph\\ephe" relative to the current working drive, on Linux it is
\"/home/ephe\".

Asteroid ephemerides are looked for in the subdirectories ast0, ast1,
ast2 .. of the ephemeris directory and, if not found there, in the
ephemeris directory itself. Asteroids with numbers 0 -- 999 are expected
in directory ast0, those with numbers 1000 -- 1999 in directory ast1,
etc.

The environment variable `SE_EPHE_PATH` is most convenient when a user has
several applications installed which all use the Swiss Ephemeris but
would normally expect the ephemeris files in different
application-specific directories. The user can override this by setting
the environment variable, which forces all the different applications to
use the same ephemeris directory. A developer should accept this
override feature and allow the sophisticated users to take advantage of
it.

A new call of [swe_set_ephe_path()]{.fn} closes the ephemeris files, but
the fixed star data already read stay in memory (see 6.2). To use the star file
[sefstars.txt]{.file} of another directory, call [swe_close()]{.fn} first,
then [swe_set_ephe_path()]{.fn} with the new directory.

## 2.3 swe_close()

```
/* close Swiss Ephemeris */
void swe_close(void);
```

[]{#Hlk477844023}At the end of your computations you can release all resources (open
files and allocated memory) used by the Swiss Ephemeris DLL.

After [swe_close()]{.fn}, **no** Swiss Ephemeris functions should be used
unless you call [swe_set_ephe_path()]{.fn} again and, if required,
[swe_set_jpl_file()]{.fn}.

For a context: [swe_ctx_close()]{.fn}, see 20.1.

## 2.4 swe_set_jpl_file()

```
/* set name of JPL ephemeris file */
void swe_set_jpl_file(char *fname);
```

[]{#Hlk477844051}If you work with the JPL ephemeris, SE uses the default file name which
is defined in [swephexp.h]{.file} as `SE_FNAME_DFT`. In version 3 of the Swiss
Ephemeris, it has the value "[de441.eph]{.file}".

If a different JPL ephemeris file is required, call the function
[swe_set_jpl_file()]{.fn} to make the file name known to the software, e.g.

```
swe_set_jpl_file("de431.eph");
```

This file must reside in the ephemeris path you are using for all your
ephemeris files.

If the file name is longer than 256 byte, [swe_set_jpl_file()]{.fn} cuts
the file name to a length of 256 bytes. The error will become visible
after the first call of [swe_calc()]{.fn}, when it will return error code
-1, zero positions, and an error message.

## 2.5 swe_version()

```
/* find out version number of your Swiss Ephemeris version */
char *swe_version(
  char *svers);
/* svers is a string variable with sufficient space to contain the version number (255 char) */
```

The function returns a pointer to the string `svers`, i.e. to the version
number of the Swiss Ephemeris that your software is using.

## 2.6 swe_get_library_path()

```
/* find out the library path of the DLL or executable */
char *swe_get_library_path(
  char *spath);
/* spath is a string variable with sufficient space to contain the library path (255 char) */
```

The function returns a pointer to the string `spath`, which contains the
path in which the executable resides. If it is running with a DLL, then
`spath` contains the path of the DLL.

## 2.7 swe_get_current_file_data()

```
This function can be used to find out the start and end date of an *.se3 or *.se1 ephemeris file after a call of swe_calc().
The function returns data from internal file structures sweph.fidat used in the *last call* to swe_calc() or swe_fixstar(). Data returned are (currently) 0 with JPL files and fixed star files. Thus, the function is only useful for ephemerides of planets or asteroids that are based on *.se3/*se1 files.
// ifno = 0 planet file sepl_xxx, or jpl file
// ifno = 1 unused in SE3, was moon file in SE2
// ifno = 2 unused in SE3, was seas_* file in SE2
// ifno = 3 other asteroid or planetary moon file, if such an object was computed
// ifno = 4 star file
// Return value: full file pathname, or NULL if no data
// tfstart = start date of file,
// tfend = end data of fila,
// denum = jpl ephemeris number 406 or 431 from which file was derived
// all three return values are zero for a jpl file or a star file.
const char *CALL_CONV swe_get_current_file_data(
  int ifno,
  double *tfstart,
  double *tfend,
  int *denum);
```

For `ifno = 0`, the returned name tells whether the data came from a file
or from the built-in ephemeris (1200 CE to 2400 CE, see 2.1): a file on
disk is returned with its directory, e.g. `/home/ephe/sepl_18.se3` or
`./sepl_18.se3`; the built-in ephemeris is returned as the bare file name
`sepl_12.se3` or `sepl_18.se3`, without a directory. An application that
ships the ephemeris files can thus detect a missing file for these years.

# 3 Planetary Positions: The functions swe_calc_ut(), swe_calc(), and swe_calc_pctr()

Before calling any of these functions or any other Swiss Ephemeris
function, **it is strongly recommended** to call the function
[swe_set_ephe_path()]{.fn}. Even if you don't want to set an ephemeris path
and use the built-in ephemeris, it is recommended to call
[swe_set_ephe_path]{.fn}(`NULL`), because this function makes important
initializations. If you don't do that, the Swiss Ephemeris may work but
the results may be not 100% consistent.

## 3.1 The call parameters

[swe_calc_ut()]{.fn} was introduced with SE version 1.60 and makes
planetary calculations easier. For the steps required, see the chapter
[The programming steps to get a planet's position](#the-programming-steps-to-get-a-planets-position).

[swe_calc_ut()]{.fn} and [swe_calc()]{.fn} work exactly the same way except
that [swe_calc()]{.fn} requires Terrestrial Time (TT) (former
[]{#Hlk477831317 .anchor}Ephemeris Time (ET)) as a parameter whereas
[swe_calc_ut()]{.fn} expects Universal Time (UT). For common astrological
calculations, you will only need [swe_calc_ut()]{.fn} and will not have to
think about the conversion between Universal Time and Terrestrial Time.

The functions [swe_calc_ut()]{.fn} and [swe_calc()]{.fn} compute positions of
planets, asteroids, lunar nodes and apogees. The parameters of these
functions are:

[]{#Hlk477830210}

```
int32 swe_calc_ut(
  double tjd_ut,
  int32 ipl,
  int32 iflag,
  double* xx,
  char* serr);
```

where

-   `tjd_ut =` [Julian day](#Hlk477330118), Universal Time
-   `ipl =` body number
-   `iflag =` a 32 bit integer containing bit flags that indicate what kind of computation is wanted
-   `xx =` array of 6 doubles for longitude, latitude, distance, speed in long., speed in lat., and speed in dist.
-   `serr[256] =` character string to return error messages in case of error.

and

[]{#Hlk477320293}

```
int32 swe_calc(
  double tjd_et,
  int32 ipl,
  int32 iflag,
  double *xx,
  char *serr);
```

same but

-   `tjd_et =` Julian day, Terrestrial time (Ephemeris time), where

```
tjd_et = tjd_ut + swe_deltat(tjd_ut)
```

A detailed description of these variables will be given in the following
sections.

[swe_calc_pctr()]{.fn} calculates planetocentric positions of planets, i.
e. positions as observed from some different planet, e.g.
Jupiter-centric ephemerides. The function can actually calculate any
object as observed from any other object, e.g. also the position of some
asteroid as observed from another asteroid or from a planetary moon. The
function declaration is as follows:

```
int32 swe_calc_pctr(
  double tjd, // input time in TT
  int32 ipl, // target object
  int32 iplctr, // center object
  int32 iflag,
  double *xxret,
  char *serr);
```

## 3.2 Bodies (int ipl)

To tell [swe_calc()]{.fn} which celestial body or factor should be
computed, a fixed set of body numbers is used. The []{#Hlk477832010
.anchor}body numbers are defined in [swephexp.h]{.file}:

```
/* planet numbers for the ipl parameter in swe_calc() */
#define SE_ECL_NUT -1
#define SE_SUN 0
#define SE_MOON 1
#define SE_MERCURY 2
#define SE_VENUS 3
#define SE_MARS 4
#define SE_JUPITER 5
#define SE_SATURN 6
#define SE_URANUS 7
#define SE_NEPTUNE 8
#define SE_PLUTO 9
#define SE_MEAN_NODE 10
#define SE_TRUE_NODE 11
#define SE_MEAN_APOG 12
#define SE_OSCU_APOG 13
#define SE_EARTH 14
#define SE_CHIRON 15
#define SE_PHOLUS 16
#define SE_CERES 17
#define SE_PALLAS 18
#define SE_JUNO 19
#define SE_VESTA 20
#define SE_INTP_APOG 21
#define SE_INTP_PERG 22
#define SE_NPLANETS 23
#define SE_FICT_OFFSET 40 // offset for fictitious objects
#define SE_NFICT_ELEM 15
#define SE_PLMOON_OFFSET 9000 // offset for planetary moons
#define SE_AST_OFFSET 10000 // offset for asteroids
```

[]{#Hlk477832209}

```
/* Hamburger or Uranian "planets" (fictitious bodies) */
#define SE_CUPIDO 40
#define SE_HADES 41
#define SE_ZEUS 42
#define SE_KRONOS 43
#define SE_APOLLON 44
#define SE_ADMETOS 45
#define SE_VULKANUS 46
#define SE_POSEIDON 47
/* other fictitious bodies */
#define SE_ISIS 48
#define SE_NIBIRU 49
#define SE_HARRINGTON 50
#define SE_NEPTUNE_LEVERRIER 51
#define SE_NEPTUNE_ADAMS 52
#define SE_PLUTO_LOWELL 53
#define SE_PLUTO_PICKERING 54
```

### 3.2.1 Additional Asteroids, Comets, Interstellar Objects

Body numbers of other asteroids are above `SE_AST_OFFSET` (= 10000) and
have to be constructed as follows:

-   `ipl =` `SE_AST_OFFSET` + `minor_planet_catalogue_number`;

e.g. Eros : `ipl` = `SE_AST_OFFSET` + 433 (= 10433)

The names of the asteroids and their catalogue numbers can be found in
[seasnam.txt]{.file}.

Some examples are:

5 Astraea

6 Hebe

7 Iris

8 Flora

9 Metis

10 Hygiea

30 Urania

42 Isis not identical with \"Isis-Transpluto\"

153 Hilda has an own asteroid belt at 4 AU

227 Philosophia

251 Sophia

259 Aletheia

275 Sapientia

279 Thule asteroid close to Jupiter

375 Ursula

433 Eros

763 Cupido different from Witte\'s Cupido

944 Hidalgo

1181 Lilith not identical with Dark Moon \'Lilith\'

1221 Amor

1387 Kama

1388 Aphrodite

1862 Apollo different from Witte\'s Apollon

3553 Damocles highly eccentric orbit between Mars and Uranus

3753 Cruithne \"second moon\" of Earth

4341 Poseidon Greek Neptune - different from Witte\'s Poseidon

4464 Vulcano fire god - different from Witte\'s Vulkanus and
intramercurian Vulcan

5731 Zeus Greek Jupiter - different from Witte\'s Zeus

7066 Nessus third named Centaur - between Saturn and Pluto

```
15760 Albion (1992 QB1) The first discovered TNO besides Pluto
```

20000 Varuna TNO

50000 Quaoar TNO

```
90377 Sedna TNO
```

136199 Eris TNO slightly smaller in size, but greater in mass than Pluto

136472 Makemake TNO

There are two ephemeris files for each named asteroid (except the main
asteroids, which are in the files sepl\*.se3), a long one and a short
one:

se09999.se1 long-term ephemeris of asteroid number 9999, 3000 BCE --
3000 CE

se09999s.se1 short ephemeris of asteroid number 9999, 1500 -- 2100 CE

s123456.se1 and s123456s.se1 are the files of asteroid number 123456.

Unnamed asteroids have a short file only. Files made from JPL Horizons
data (about 2700 near-Earth asteroids and other special cases, also
some named ones such as 1566 Icarus) are short files covering 1600 --
2100 CE. How the asteroid files are computed and how accurate they are
is described in the chapter "Asteroids" of the general documentation
(swisseph).

The larger file is about 10 times the size of the short file.
[swe_calc()]{.fn} tries the long one and on failure automatically takes the
short one.

Asteroid ephemerides are looked for in the subdirectories ast0, ast1,
ast2 .. ast9 etc. of the ephemeris directory and, if not found there, in
the ephemeris directory itself. Asteroids with numbers 0 -- 999 are
expected in directory ast0, those with numbers 1000 -- 1999 in directory
ast1 etc.

Note that not all []{#Hlk477863570 .anchor}[]{#Hlk478116834}asteroids can be computed
for the whole time range 3000 BCE to 3000 CE. The orbits of some of them
are extremely sensitive to perturbations by major planets. E.g.
*Chiron*, cannot be computed for the time before 675 CE and after 4650
CE because close encounters with Saturn make its orbit impredictable
before or after. Outside this time range, Swiss Ephemeris returns the
error code, an error message, and a position value 0. Note that the
users will **have to handle** this case in their program. Computing
Chiron transits for Jesus or Alexander the Great will not work.

The same is true for *Pholus* before 2959 BCE and after 7309 CE. There
are similar
restrictions with other planet-crossing asteroids, e.g. with the earth
crossers 1862 *Apollo*, 99942 *Apophis*, 217628 *Lugh*, etc., which are
available only for a few centuries or decades.

**NOTE** on asteroid names:

Asteroid names are listed in the file [seasnam.txt]{.file}. This file is in the
ephemeris directory.

**Comets and interstellar objects**

The Swiss Ephemeris provides ephemerides of a few selected comets under
the following pseudo-MPC numbers:

S99999032s.se1 99999032 Churyumov-Ger = Comet 67P/Churyumov-Gerasimenko

S99999043s.se1 99999043 Neowise = Comet C/2020 F3 (NEOWISE)

S99999044.se1 99999044 Halley = Comet 1P/Halley

S99999046.se1 99999046 Hale-Bopp = Comet Hale-Bopp (C/1995 O1)

S99999047.se1 99999047 West = Comet West (C/1975 V1-A)

S99999045.se1 99999045 Oumuamua = 1I/\'Oumuamua (A/2017 U1)

### 3.2.2 Planetary moons and body centers

Ephemerides of planetary moons and centers of body (COB) were introduced
with SE 2.10.

Their SE body numbers are between `SE_PLMOON_OFFSET` (= 9000) and
`SE_AST_OFFSET` (= 10000) and are constructed as follows:

-   `ipl =` `SE_PLMOON_OFFSET` + `planet_number` \* 100 + moon number in JPL
Horizons;

e.g., Jupiter moon Io: `ipl` = `SE_PLMOON_OFFSET` + `SE_JUPITER` (= 5) \* 100
+ 1 (= 9501).

```
Centers of body (COB) are calculated the same way, i.e. like a planetary moon but with the "moon number" 99;
e.g. Jupiter center of body: ipl = SE_PLMOON_OFFSET + SE_JUPITER * 100 + 99 (= 9599)
Moons of Mars: 9401 -- 9402
Moons of Jupiter: 9501 -- 95xx; Center of body: 9599
Moons of Saturn: 9601 -- 96xx; Center of body: 9699
Moons of Uranus: 9701 -- 97xx; Center of body: 9799
Moons of Neptune: 9801 -- 98xx; Center of body: 9899
Moons of Pluto: 9901 -- 99xx; Center of body: 9999
```

A full list of existing planetary moons is found here:
<https://en.wikipedia.org/wiki/List_of_natural_satellites> (retrieved 6
april 2026).

The ephemeris files of the planetary moons and COB are in **the
subdirectory sat.** Like the subdirectories of asteroids, the directory
sat must be created in the path which is defined using the function
[swe_set_ephe_path()]{.fn}.

The ephemeris files can be downloaded from here:

<https://github.com/aloistr/swisseph/tree/master/ephe/sat>

The list of objects available in the Swiss Ephemeris is:

```
9401 Phobos/Mars
9402 Deimos/Mars
9501 Io/Jupiter
9502 Europa/Jupiter
9503 Ganymede/Jupiter
9504 Callisto/Jupiter
9599 Jupiter/COB
9601 Mimas/Saturn
9602 Enceladus/Saturn
9603 Tethys/Saturn
9604 Dione/Saturn
9605 Rhea/Saturn
9606 Titan/Saturn
9607 Hyperion/Saturn
9608 Iapetus/Saturn
9699 Saturn/COB
9701 Ariel/Uranus
9702 Umbriel/Uranus
9703 Titania/Uranus
9704 Oberon/Uranus
9705 Miranda/Uranus
9799 Uranus/COB
9801 Triton/Neptune
9802 Triton/Nereid
9808 Proteus/Neptune
9899 Neptune/COB
9901 Charon/Pluto
9902 Nix/Pluto
9903 Hydra/Pluto
9904 Kerberos/Pluto
9905 Styx/Pluto
9999 Pluto/COB
```

The maximum differences between barycenter and center of body (COB) are:

```
Mars (0.2 m, irrelevant to us)
Jupiter 0.075 arcsec (jd 2468233.5)
Saturn 0.053 arcsec (jd 2463601.5)
Uranus 0.0032 arcsec (jd 2446650.5)
Neptune 0.0036 arcsec (jd 2449131.5)
Pluto 0.088 arcsec (jd 2437372.5)
(from one-day-step calculations over 150 years)
```

If you prefer using COB rather than barycenters, you should understand
that:

-   The performance is not as good for COB as for barycenters. With
transit calculations you could run into troubles.
-   The ephemerides cover 1800 to 2199, except Phobos (1900 - 2047),
    Deimos and Mimas (1800 - 2099), Proteus (1900 - 2099) and the Pluto
    system (1801 - 2198).

### 3.2.3 Fictitious planets

Fictitious planets have numbers greater than or equal to 40. Since
release 3.02 the orbital elements of the file [seorbel.txt]{.file} of the
distribution are compiled into the library, so all its bodies are
available without a file. The file is in the folder ephe/optional of the
distribution; it belongs into the ephemeris path only if you want to
change the elements or add your own fictitious planets.

The function [swe_calc_ut()]{.fn} (or [swe_calc()]{.fn}) looks for the file
[seorbel.txt]{.file} in the ephemeris path set by [swe_set_ephe_path()]{.fn}. A file
found there has priority over the built-in data; it is read once and kept
until [swe_close()]{.fn} or [swe_set_ephe_path()]{.fn}. A library built with
`SE3_NOBUILTIN` has no built-in data; without a file it uses the built-in
orbital elements of the above mentioned [Uranian planets](#Hlk477832209)
and some other bodies (the first 15 bodies). The planet number of a
fictitious planet is defined as

-   `ipl =` `SE_FICT_OFFSET_1` + `number_of_object_in_seorbel_txt`;

e.g. for Kronos: `ipl` = 39 + 4 = 43.

The format of the file [seorbel.txt]{.file}, an excerpt and the rules for the
orbital elements (T terms, equinox, geocentric orbits) are in the
Appendix, [31.1](#the-file-seorbel.txt).

### 3.2.4 Obliquity and nutation

[]{#Hlk477832844 .anchor}The body number `SE_ECL_NUT` can be used to
compute the obliquity of the ecliptic and the nutation. Of course,
nutation is automatically taken into account by [swe_calc()]{.fn} with
planetary positions. However, sometimes ecliptic obliquity and nutation
will be needed as a separate values.

```
iflgret = swe_calc(tjd_et, SE_ECL_NUT, 0, x, serr);
```

x is an array of 6 doubles as usual. They will be filled as follows:

-   `x[0] =` true obliquity of the Ecliptic (includes nutation)
-   `x[1] =` mean obliquity of the Ecliptic
-   `x[2] =` nutation in longitude
-   `x[3] =` nutation in obliquity

```
x[4] = x[5] = 0
```

The nutation is that of the model IAU 2000B, without its fixed offsets
(see swisseph3.pdf, Appendix J).

## 3.3 Options chosen by flag bits (long iflag)

### 3.3.1 The use of flag bits

If no bits are set, i.e. if `iflag` == 0, [swe_calc()]{.fn} computes what
common astrological ephemerides (as available in book shops) show, i.e.
an [apparent](#Hlk477833007) body position in **geocentric** ecliptic
polar coordinates (longitude, latitude, and distance) relative to the
true [equinox of the date](#true-or-mean-equinox-of-date).

If the speed of the body is required, set `iflag` = `SEFLG_SPEED`.

For mathematical points as the mean lunar node and the mean apogee,
there is no apparent position. [swe_calc()]{.fn} returns true positions for
these points.

If you need another kind of computation, use the flags explained in the
following paragraphs (c.f. [swephexp.h]{.file}). Their names begin with
\'SEFLG\_\'. To combine them, you have to concatenate them
(inclusive-or) as in the following example:

```
iflag = SEFLG_SPEED | SEFLG_TRUEPOS; (or: iflag = SEFLG_SPEED + SEFLG_TRUEPOS;) // C
iflag = SEFLG_SPEED or SEFLG_TRUEPOS;(or: iflag = SEFLG_SPEED + SEFLG_TRUEPOS;) // Pascal
```

With this value of `iflag`, [swe_calc()]{.fn} will compute true positions
(i.e. not accounted for light-time) with speed.

The flag bits, which are defined in [swephexp.h]{.file}, are:

```
#define SEFLG_JPLEPH 1L // use JPL ephemeris
#define SEFLG_SWIEPH 2L // use compressed SWISSEPH ephemeris, default
#define SEFLG_MOSEPH SEFLG_SWIEPH // Moshier ephemeris removed in SE3, defined for old programs
#define SEFLG_HELCTR 8L // return heliocentric position
#define SEFLG_TRUEPOS 16L // return true positions, not apparent
#define SEFLG_J2000 32L // no precession, i.e. give J2000 equinox
#define SEFLG_NONUT 64L // no nutation, i.e. mean equinox of date
#define SEFLG_SPEED3 128L // speed from 3 positions (do not use this, rather use SEFLG_SPEED, which is faster and more precise.)
#define SEFLG_SPEED 256L // high precision speed (analyt. comp.)
#define SEFLG_NOGDEFL 512L // ignore gravitational deflection
#define SEFLG_NOABERR 1024L // ignore 'annual' aberration of light
#define SEFLG_ASTROMETRIC (SEFLG_NOABERR|SEFLG_NOGDEFL) // astrometric positions
// i.e. with light-time, but without aberration and
// light deflection */
#define SEFLG_EQUATORIAL 2048L // equatorial positions
#define SEFLG_XYZ 4096L // cartesian, not polar, coordinates
#define SEFLG_RADIANS 8192L // coordinates in radians, not degrees
#define SEFLG_BARYCTR 16384L // barycentric positions
#define SEFLG_TOPOCTR (32*1024L) // topocentric positions
#define SEFLG_SIDEREAL (64*1024L) // sidereal positions
#define SEFLG_ICRS (128*1024L) // ICRS (reference frame of JPL ephemerides,
// "International Celestial Reference System")
#define SEFLG_DPSIDEPS_1980 (256*1024) /* reproduce JPL Horizons
* 1962 - today to 0.002 arcsec. */
#define SEFLG_JPLHOR SEFLG_DPSIDEPS_1980
#define SEFLG_JPLHOR_APPROX (512*1024) /* approximate JPL Horizons 1962 - today */
#define SEFLG_CENTER_BODY (1024*1024) /* calculate position of center of body (COB) of
planet, not barycenter of its system */
// Note, COB can be calculated either
// - ipl = SE_JUPITER with iflag |= SEFLG_CENTER_BODY or
// - ipl = 9599 (= 9000 + SE_JUPITER * 100 + 99) without any additional bit in iflag
```

### 3.3.2 Ephemeris flags

The flags to choose an ephemeris are: (s. [swephexp.h]{.file})

```
SEFLG_JPLEPH /* use JPL ephemeris */
SEFLG_SWIEPH /* use Swiss Ephemeris */
```

The Moshier ephemeris (`SEFLG_MOSEPH`, value 4 in SE2 and SE1) has been removed in SE3. The flag is still defined, equal to `SEFLG_SWIEPH`, so that old programs still compile; they get the compressed Swiss Ephemeris. Programs and language bindings that pass the old value 4 directly also get the Swiss Ephemeris; [swe_calc()]{.fn} then returns `SEFLG_SWIEPH`, not 4.

[]{#Hlk477833574}If none of these flags is specified, [swe_calc()]{.fn} tries to compute the
default ephemeris. The default ephemeris is defined in [swephexp.h]{.file}:

```
#define SEFLG_DEFAULTEPH SEFLG_SWIEPH // the compressed ephemeris
```

If the data files of the compressed ephemeris are not found in the
system, SE3 uses built-in data. The time range is limited to 1200 CE --
2400 CE.

(If the data files are missing, older versions SE2 or SE1 provide a
position from the Moshier ephemeris for 3000 BCE to 3000 CE; however,
accuracy is considerably reduced and performance is considerably
slower.)

### 3.3.3 Speed flag

[swe_calc()]{.fn} does not compute speed if you do not add the speed flag
`SEFLG_SPEED`, e.g.

```
iflag |= SEFLG_SPEED;
```

The computation of speed is usually cheap, so you may set this bit by
default even if you do not need the speed.

### 3.3.4 Coordinate systems, degrees and radians

`SEFLG_EQUATORIAL` returns []{#Hlk477833734 .anchor}equatorial positions:
right ascension and declination.

`SEFLG_XYZ` returns []{#Hlk477833826 .anchor}x, y, z coordinates instead
of longitude, latitude, and distance.

`SEFLG_RADIANS` returns position in []{#Hlk477833841 .anchor}radians
rather than degrees.

E.g. to compute right ascension and declination, write:

```
iflag = SEFLG_SWIEPH | SEFLG_SPEED | SEFLG_EQUATORIAL;
```

**NOTE** concerning equatorial coordinates: With sidereal modes
`SE_SIDM_J2000`, `SE_SIDM_B1950`, `SE_SIDM_J1900`, `SE_SIDM_GALALIGN_MARDYKS` or
if the sidereal flag `SE_SIDBIT_ECL_T0` is set, [swe_calc()]{.fn} provides
right ascension and declination relative to the mean equinox of the
reference epoch (J2000, B1950, J1900, etc.).

With other sidereal modes or ayanamshas right ascension and declination
are given relative to the mean equinox of date.

### 3.3.5 Specialties (going beyond common interest)

#### 3.3.5.1 True or apparent positions

Common ephemerides provide []{#Hlk477833007 .anchor}apparent geocentric
positions. Since the journey of the light from a planet to the Earth
takes some time, the planets are never seen where they actually are, but
where they were a few minutes or hours before. Astrology uses to work
with the positions **we see**. (More precisely: with the positions we
would see, if we stood at the center of the Earth and could see the sky.
Actually, the geographical position of the observer could be of
importance as well and topocentric positions could be computed, but this
is usually not taken into account in astrology.).

The geocentric position for the Earth (`SE_EARTH`) is returned as zero.

To compute the []{#Hlk477834072 .anchor}**true** geometrical position
of a planet, disregarding light-time, you have to add the flag
`SEFLG_TRUEPOS`.

#### 3.3.5.2 Topocentric positions

To compute topocentric positions, i.e. positions referred to the place
of the observer (the birth place) rather than to the center of the
Earth, do as follows:

-   call [swe_set_topo]{.fn}(`geo_lon`, `geo_lat`, `altitude_above_sea`) (The
    geographic longitude and latitude must be in degrees, decimal, the
    altitude in meters.)

-   add the flag `SEFLG_TOPOCTR` to `iflag`

-   call [swe_calc]{.fn}(\...)

#### 3.3.5.3 Heliocentric positions

To compute a heliocentric position, add `SEFLG_HELCTR` to `iflag`.

A heliocentric position can be computed for all planets including the
moon. For the sun, lunar nodes and lunar apogees the coordinates are
returned as zero; **no error message appears**.

#### 3.3.5.4 Barycentric positions

`SEFLG_BARYCTR` produces coordinates referred to the solar system
barycenter.

A barycentric position can be computed for all planets including the sun
and moon. For the lunar nodes and lunar apogees the coordinates are
returned as zero; no error message appears.

The barycentric Sun of the compressed Swiss Ephemeris has "only" a
precision of 0.1". For more precise barycentric positions, the original
JPL ephemeris should be used with the flag `SEFLG_JPLEPH`.

If you still use SE 1 or SE2, please note that the barycentric option
does not work with the Moshier ephemeris.

#### 3.3.5.5 Astrometric positions

For astrometric positions, which are sometimes given in the Astronomical
Almanac, the light-time correction is computed, but annual aberration
and the light-deflection by the sun are neglected. Such data can be
reproduced using `SEFLG_NOABERR` \| `SEFLG_NOGDEFL`. For positions related
to the mean equinox of 2000, you must set `SEFLG_J2000` \| `SEFLG_NONUT`, as
well.

#### 3.3.5.6 True or mean equinox of date

[swe_calc()]{.fn} usually computes the positions as referred to the true
equinox of the date (i.e. with nutation). If you want the mean equinox,
you can turn nutation off, using the flag bit `SEFLG_NONUT`.

#### 3.3.5.7 J2000 positions, ICRS-positions and positions referred to other equinoxes

[swe_calc()]{.fn} usually computes the positions as referred to the equinox
of date. `SEFLG_J2000` provides data referred to the equinox J2000.
Usually, you may want to add `SEFLG_NONUT`, as well, for the *mean*
equinox J2000.

For positions relative to the ICRS (Internation Celestial Reference
System), also add the flag `SEFLG_ICRS`.

For positions referred to other equinoxes, `SEFLG_SIDEREAL` has to be set
and the equinox specified by [swe_set_sid_mode()]{.fn}. For more
information, read the description of this function.

#### 3.3.5.8 Sidereal positions

To compute sidereal positions, set bit `SEFLG_SIDEREAL` and use the
function [swe_set_sid_mode()]{.fn} in order to define the ayanamsha you
want. For more information, read the description of this function.

#### 3.3.5.9 JPL Horizons positions

For apparent positions of the planets, JPL Horizons follows an approach
different from Astronomical Almanac. Its positions are not referred to
the same reference frame. The difference in RA amounts to about 53 mas
and is almost constant. For more details see the general documentation
of the Swiss Ephemeris in swisseph3.pdf, Appendix C,
"Swiss Ephemeris and JPL Horizons System of NASA".

Apparent positions of JPL Horizons can be reproduced with about 0.001
arcsec precision using the flag `SEFLG_JPLHOR`. For best accuracy, files
with the daily Earth orientation parameters (EOP) `delta_psi` and
`delta_eps` relative to the IAU 1980 precession/nutation model must be
downloaded and saved in the ephemeris path defined by
[swe_set_ephe_path()]{.fn}. The EOP files are found on the IERS website:

<http://www.iers.org/IERS/EN/DataProducts/EarthOrientationData/eop.html>
(retrieved 6 april 2026)

The following files are required:

1\. EOP 08 C04 (IAU1980) - one file (1962-now)

Put this file into your ephemeris path and rename it as
"eop_1962_today.txt".

2\. finals.data (IAU1980)

Put this file into your ephemeris path, too, and rename it as
"eop_finals.txt".

If the Swiss Ephemeris does not find these files, it defaults to
`SEFLG_JPLHORA`, which is a very good approximation of Horizons, at least
for 1962 to present.

`SEFLG_JPLHORA` can be used independently for the whole time range of the
Swiss Ephemeris.

Note, the Horizons mode works only with planets and fixed stars. With
lunar nodes and apsides, we use our standard methods.

## 3.4 Position and Speed (double xx\[6\])

[swe_calc()]{.fn} returns the coordinates of position and velocity in the
following order:

| Ecliptic position | Equatorial position (`SEFLG_EQUATORIAL`) |
|----------------------------|--------------------------------------|
| longitude | right ascension |
| latitude | declination |
| distance in AU | distance in AU |
| speed in longitude (deg/day) | speed in right ascension (deg/day) |
| speed in latitude (deg/day) | speed in declination (deg/day) |
| speed in distance (AU/day) | speed in distance (AU/day) |

If you need rectangular coordinates (`SEFLG_XYZ`), [swe_calc()]{.fn} returns
x, y, z, dx, dy, dz in AU.

Once you have computed a planet, e.g., in ecliptic coordinates, its
equatorial position or its rectangular coordinates are available, too.
You can get them very cheaply (little CPU time used), calling again
[swe_calc()]{.fn} with the same parameters, but adding `SEFLG_EQUATORIAL` or
`SEFLG_XYZ` to `iflag`, [swe_calc()]{.fn} will not compute the body again, just
return the data specified from internal storage.

## 3.5 Error handling and return values

[swe_calc_ut()]{.fn}, [swe_calc()]{.fn}, [swe_fixstar2_ut()]{.fn}, and
[swe_fixstar2()]{.fn} ([swe_fixstar_ut()]{.fn}, [swe_fixstar()]{.fn}) return a
32-bit integer value. This value is \>= 0, if the function call was
successful, and \< 0, if a fatal error has occurred. In addition, an
error string or a warning can be returned in the string parameter `serr`.

A []{#Hlk477831866 .anchor}**fatal error code (\< 0)** and an error
string are returned in one of the following cases:

-   if an illegal [body number](#Hlk477832010) has been specified;

-   if a Julian day beyond the ephemeris limits has been specified;

-   if the length of the ephemeris file is not correct (damaged file);

-   on read error, e.g. a file index points to a position beyond file
    length (data on file are corrupt);

-   if the copyright section in the ephemeris file has been destroyed.

If any of these errors occurs:

-   the return code of the function is -1;

-   the position and speed variables are set to zero;

-   the type of error is indicated in the error string `serr`, e.g.;

```
error: SwissEph file 'sepl_06.se3' not found in PATH '...'
```

In this case, the ephemeris file "sepl_06.se3" is not available in its
directory path.

**On success**, the return code contains flag bits that indicate what
kind of computation has been done. This value will usually be equal to
`iflag`, however sometimes may differ from it. If an option specified in
`iflag` cannot be fulfilled or makes no sense, [swe_calc()]{.fn} just does
what can be done.

Some flags may be removed by [swe_calc()]{.fn}, if they are incompatible
with other flags, e.g.:

-   if two ephemerides (`SEFLG_JPLEPH`, `SEFLG_SWIEPH`) are combined.

-   if the topocentric flag (`SEFLG_TOPOCTR`) is combined with the
    heliocentric (`SEFLG_HELCTR`) or the barycentric flag (`SEFLG_BARYCTR`).

-   etc.

Some flags may be added automatically:

-   If no ephemeris flag was specified, the return value contains
    `SEFLG_SWIEPH`;

-   With J2000 calculations (`SEFLG_J2000`) or other sidereal calculations
    (`SEFLG_SIDEREAL`), the no-nutation flag (`SEFLG_NONUT`) is
    automatically added;

-   With heliocentric (`SEFLG_HELCTR`) and barycentric (`SEFLG_BARYCTR`)
    calculations, the flags for "no aberration" (`SEFLG_NOABERR`) and "no
    light deflection" (`SEFLG_NOGDEFL`) are added.

Positive values of `return_code` need not be checked, but maybe useful for
debugging purposes or for understanding what exactly has been done by
the function.

# 4 Functions to find crossings of planets over positions

These functions find the crossing of the Sun over a given ecliptic
position:

```
double swe_solcross(
  double x2cross,
  double tjd_et,
  int32 iflag,
  char *serr);
double swe_solcross_ut(
  double x2cross,
  double tjd_ut,
  int32 iflag,
  char *serr);
```

Return value: double `jx` = time of next crossing, in Ephemeris Time or
Universal Time.

In case of error, a value of `jx` \< `tjd` is returned. Because the crossing
search is always forward in time, returning an earlier time is an
indication of error. In addition, string `serr` will contain error
details.

The precision is 1 milliarcsecond, i.e. at the returned time the Sun is
closer than 0.001 arcsec to `x2cross`.

These flag bits in `iflag` can be useful:

`SEFLG_TRUEPOS`

`SEFLG_NONUT`

`SEFLG_EQUATORIAL` (`x2cross` is a right ascension value, a point on the
equator, and not on the ecliptic)

These functions find the crossing of the Moon over a given ecliptic
position:

```
double swe_mooncross(
  double x2cross,
  double tjd_et,
  int32 iflag,
  char *serr);
double swe_mooncross_ut(
  double x2cross,
  double tjd_ut,
  int32 iflag,
  char *serr);
```

Return value: double `jx` = time of next crossing, in Ephemeris Time or
Universal Time.

In case of error, a value of `jx` \< `tjd` is returned. Because the crossing
search is always forward in time, returning an earlier time is an
indication of error. In addition, string `serr` will contain error details
(unless it is a `NULL` pointer)

The precision is 1 milliarcsecond, i.e. at the returned time the Moon is
closer than 0.001 arcsec to `x2cross`.

These flag bits in `iflag` can be useful:

`SEFLG_TRUEPOS`

`SEFLG_NONUT`

`SEFLG_EQUATORIAL` (`x2cross` is a right ascension value, a point on the
equator, and not on the ecliptic)

These functions find the crossing of the Moon over its true node, i.e.
crossing through the ecliptic:

```
double swe_mooncross_node(
  double tjd_et,
  int32 iflag,
  double *xlon,
  double *xlat,
  char *serr);
double swe_mooncross_node_ut(
  double tjd_ut,
  int32 iflag,
  double *xlon,
  double *xlat,
  char *serr);
```

Return value: double `jx` = time of next crossing, in Ephemeris Time or
Universal Time.

In case of error, a value of `jx` \< `tjd` is returned. Because the crossing
search is always forward in time, returning an earlier time is an
indication of error. In addition, string `serr` will contain error details
(unless it is a `NULL` pointer)

The position of the Moon at the moment of crossing is returned in `xlon`
and `xlat`, with `xlat` very close to zero.

There are currently no functions for geocentric crossings of other
planets. Their movement is more complex because they can become
stationary and retrograde and make multiple crossings in a short period
of time.

There are however functions for heliocentric crossings over a position
`x2cross`:

```
int32 swe_helio_cross(
  int32 ipl,
  double x2cross,
  double tjd_ut,
  int32 iflag,
  int32 dir,
  double *jx,
  char *serr);
int32 swe_helio_cross_ut(
  int32 ipl,
  double x2cross,
  double tjd_ut,
  int32 iflag,
  int32 dir,
  double *jx,
  char *serr);
```

`ipl` is the planet number. Only objects which have a heliocentric orbit
are possible.

dir \>= 0 indicates search forward in time, dir \< 0 indicates search
backward in time. It is recommended to use `dir =` 1 or `dir =` -1.

Return value \< 0 indicates an error, with error details in string `serr`
(unless `serr` is a `NULL` pointer).

The crossing time is returned via parameter `jx`.

# 5 The function swe_get_planet_name()

This function allows you to []{#Hlk477834622 .anchor}find a planetary
or asteroid name, when the planet number is given. The function
definition is:

[]{#Hlk477324852}

```
char* swe_get_planet_name(
  int32 ipl,
  char *spname);
```

If an asteroid name is wanted, the function does the following:

-   The name is first looked for in the asteroid file.

-   Because many asteroids, especially the ones with high catalogue
    numbers, have no names yet (or have only a preliminary designation
    like 1968 HB), and because the Minor Planet Center of the IAU add
    new names quite often, it happens that there is no name in the
    asteroid file although the asteroid has already been given a name.
    For this reason, we also have the file [seasnam.txt]{.file}, a file that
    contains a list of all named asteroids and is usually more up to
    date. If [swe_calc()]{.fn} finds a preliminary designation, it looks
    for a name in this file.

The file [seasnam.txt]{.file} can be updated by the user. To do this, download
the names list from the Minor Planet Center
<https://www.minorplanetcenter.net/iau/lists/MPNames.html> (retrieved 25
october 2026), rename it as [seasnam.txt]{.file}, and move it into your ephemeris
directory.

The file [seasnam.txt]{.file} need not be sorted in any way. There must be one
asteroid per line, first its catalogue number, then its name. The
asteroid number may or may not be in brackets.

Example:

```
(3192) A'Hearn
(3654) AAS
(8721) AMOS
(3568) ASCII
(2848) ASP
(677) Aaltje
...
```

# 6 Fixed stars functions

The following functions are used to calculate positions of fixed stars.

## 6.1 Different functions for calculating fixed star positions

The function [swe_fixstar_ut()]{.fn} does exactly the same as
[swe_fixstar()]{.fn} except that it expects Universal Time rather than
Terrestrial Time (Ephemeris Time) as an input value. (cf.
[swe_calc_ut()]{.fn} and [swe_calc()]{.fn}) For more details, see under 6.2
[swe_fixstar()]{.fn}.

In the same way, the function [swe_fixstar2_ut()]{.fn} does the same as
[swe_fixstar2()]{.fn} except that it expects Universal Time as input time.

The functions [swe_fixstar2_ut()]{.fn} and [swe_fixstar2()]{.fn} were
introduced with SE 2.07. They do the same as [swe_fixstar_ut()]{.fn} and
[swe_fixstar()]{.fn} except that they are a lot faster and have a slightly
different behavior, explained below.

For new projects, we recommend using the new functions
[swe_fixstar2_ut()]{.fn} and [swe_fixstar2()]{.fn}. Performance will be a lot
better *if a great number of fixed star calculations are done*. If
performance is a problem with your old projects, we recommend replacing
the old functions by the new ones. However, the output should be checked
carefully, because the behavior of the old and new functions is not
exactly identical. (explained below)

## 6.2 swe_fixstar2_ut(), swe_fixstar2(), swe_fixstar_ut(), swe_fixstar()

[]{#Hlk477325162}[]{#Hlk477325176}

```
int32 swe_fixstar2_ut(
  char* star,
  double tjd_ut,
  int32 iflag,
  double* xx,
  char* serr);
int32 swe_fixstar2(
  char *star,
  double tjd_et,
  int32 iflag,
  double* xx,
  char* serr);
int32 swe_fixstar_ut(
  char* star,
  double tjd_ut,
  int32 iflag,
  double* xx,
  char* serr);
int32 swe_fixstar(
  char *star,
  double tjd_et,
  int32 iflag,
  double* xx,
  char* serr);
```

where:

-   `star =` name of fixed star to be searched, returned name of found star
-   `tjd_ut =` Julian day in Universal Time ([swe_fixstar2_ut()]{.fn},
[swe_fixstar_ut()]{.fn})

-   `tjd_et =` Julian day in Terrestrial Time (Ephemeris Time)
([swe_fixstar2()]{.fn}, [swe_fixstar()]{.fn})

-   `iflag =` an integer containing several flags that indicate what kind of
computation is wanted

-   `xx =` array of 6 doubles for longitude, latitude, distance, speed in long., speed in lat., and speed in dist.
-   `serr[256] =` character string to contain error messages in case of
error.

Since release 3.02 the stars of the file [sefstars.txt]{.file} of the
distribution are compiled into the library, so the fixed stars functions
work without a file. The file is in the folder ephe/optional of the
distribution; it belongs into the ephemeris path only if you want to
change star data or add your own stars.

The fixed stars functions search the file [sefstars.txt]{.file} in the
ephemeris path. A file found there has priority over the built-in data;
without a file, [swe_get_current_file_data()]{.fn} with ifno = 4 returns the
bare file name "sefstars.txt" for the built-in data. The search for the
file happens once, until [swe_close()]{.fn} or [swe_set_ephe_path()]{.fn}. A
library built with `SE3_NOBUILTIN` has no built-in data.

The fixed star functions keep star data in memory until [swe_close()]{.fn}:
[swe_fixstar2()]{.fn} and [swe_fixstar2_mag()]{.fn} all stars of the file,
[swe_fixstar()]{.fn} and [swe_fixstar_mag()]{.fn} the star of the last call. To change to another star file, call
[swe_close()]{.fn} and then [swe_set_ephe_path()]{.fn} with the directory of
the new file; after [swe_set_ephe_path()]{.fn} alone, these stars are
still taken from the old file (see 2.2).

The parameter []{#Hlk477835149 .anchor}star must provide for at least
81 characters with [swe_fixstar2()]{.fn}, [swe_fixstar2_ut()]{.fn} and
[swe_fixstar2_mag()]{.fn}, 41 characters with [swe_fixstar()]{.fn},
[swe_fixstar_ut()]{.fn} and [swe_fixstar_mag()]{.fn} for the returned star
name. If a star is found, its name
is returned in this field in the following format:\
`traditional_name`, `nomenclature_name` e.g. \"Aldebaran,alTau\".

The nomenclature name is usually the so-called Bayer designation or the
Flamsteed designation, in some cases also Henry Draper (HD) or other
designations.

As for the explanation of the other parameters, see **[swe_calc()]{.fn}.**

Barycentric positions have not been implemented. The difference between
geocentric and heliocentric fix star position is noticeable and arises
from parallax and gravitational deflection.

The function has three modes to []{#Hlk477835264 .anchor}search for a
star in the file [sefstars.txt]{.file}:

Behavior of the functions:

-   star contains a traditional name: the function returns the first
    star in the file [sefstars.txt]{.file} whose traditional name fits the
    requested name. All names are mapped to lower case before comparison
    and white spaces are removed.

    If star has n characters, only the first n characters of the
    traditional name field are compared.

    Note that the function overwrites the variable `star`. Both the full
    traditional name and the nomenclature name are copied into the
    variable, separated by a comma. E.g. if star is given the value
    "aldeb", then [swe_fixstar()]{.fn} overwrites this with
    "Aldebaran,alTau". The new string can also be used for a new search
    of the same star.

Changed behavior with [swe_fixstar2()]{.fn} and [swe_fixstar2_ut()]{.fn}: The
search string must match the complete star name. If you want to use a
partial string, you have to add the wildcard character '%' to the search
string, e.g. "aldeb%". (The old functions treat each search string as
ending with a wildcard.)

The '%' can only be used at the end of the search string and only with
the traditional star name, not with nomenclature names (i.e. not with
Bayer or Flamsteed designations).

Note that the function overwrites the variable `star`. Both the full
traditional name and the nomenclature name are copied into the variable,
separated by a comma. E.g. if star is given the value "aldeb", then
[swe_fixstar()]{.fn} overwrites this with "Aldebaran,alTau". The new string can
also be used with a new call of the same star.

-   star contains a comma, followed by a nomenclature name, e.g.
    \",alTau\": the search string is understood to be the nomenclature
    name (the second field in a star record). Letter case is observed in
    the comparison for nomenclature names.

-   star contains a positive number (in ASCII string format, e.g.
    \"234\"):

Changed behavior: The numbering of stars follows a sorted list of
nomenclature names. (With the old functions, the n-th star of the fixed
star file is returned.) Here, too, star will be overwritten by the
traditional name and the nomenclature name, separated by a comma, e.g.
"Aldebaran,alTau".

For correct spelling of nomenclature names, see file [sefstars.txt]{.file}.
Nomenclature names are usually Bayer designations and are composed of a
Greek letter and the name of a star constellation. The Greek letters
were originally used to write numbers, therefore they actually number
the stars of the constellation. The abbreviated nomenclature names we
use in [sefstars.txt]{.file} are constructed from two lowercase letters for the
Greek letter (e.g. "al" for "alpha", except "omi" for "omicron" and
"ome" for "omega") and three letters for the constellation (e.g. "Tau"
for "Tauri").

The searching of stars by sequential number (instead of name or
nomenclature name) is a practical feature if one wants to list all
stars:

```
for i=1; i<10000; i++) { // choose any number greater than number of lines (stars) in file
sprintf(star, "%d", i);
returncode = swe_fixstar2(star, tjd, ...);
... whatever you want to do with the star positions ...
if (returncode == ERR)
break;
}
```

The two families of functions number the stars differently:
[swe_fixstar()]{.fn}, [swe_fixstar_ut()]{.fn} and [swe_fixstar_mag()]{.fn}
count the lines of [sefstars.txt]{.file} that are not comments, in the
order of the file. [swe_fixstar2()]{.fn}, [swe_fixstar2_ut()]{.fn} and
[swe_fixstar2_mag()]{.fn} count the stars in the alphabetical order of
their nomenclature names; consecutive lines with the same nomenclature
name (e.g. Deneb and Deneb Adige, both alCyg) count as one star. With the delivered file, "17" is
Shapley Supercluster with [swe_fixstar()]{.fn} and Maia with
[swe_fixstar2()]{.fn}. Both can be used in the loop above; a number
stored by a program refers only to the function that produced it.

The function should survive damaged [sefstars.txt]{.file} files which contain
illegal data and star names exceeding the accepted length. Such fields
are cut to acceptable length.

There are a few special entries in the file [sefstars.txt]{.file}:

```
# Gal. Center (SgrA*) according to Simbad database,
# speed of SgrA* according to Reid (2004), "The Proper Motion of Sagittarius A*",
# p. 873: -3.151 +- 0.018 mas/yr, -5.547 +- 0.026 mas/yr. Component in RA must be
# multiplied with cos(decl).
Galactic Center,SgrA*,ICRS,17,45,40.03599,-29,00,28.1699,-2.755718425,-5.547, 0.0,0.125,999.99, 0, 0
# Great Attractor, near Galaxy Cluster ACO 3627, at gal. coordinates
# 325.3, -7.2, 4844 km s-1 according to Kraan-Korteweg et al. 1996,
# Woudt 1998
Great Attractor,GA,2000,16,15,02.836,-60,53,22.54,0.000,0.00,0.0,0.0000159,999.99, 0, 0
# Virgo Cluster, according to NED (Nasa Extragalactic Database)
Virgo Cluster,VC,2000,12,26,32.1,12,43,24,0.000, 0.00, 0.0,0.0000,999.99, 0, 0
# The solar apex, or the Apex of the Sun's Way, refers to the direction that the Sun travels
# with respect to the so-called Local Standard of Rest.
Apex ,Apex,1950,18,03,50.2, 30,00,16.8, 0.000, 0.00,-16.5,0.0000,999.99, 0, 0
# Galactic Pole acc. to Liu/Zhu/Zhang, „Reconsidering the galactic coordinate system",
# Astronomy & Astrophysics No. AA2010, Oct. 2010, p. 8.
# It is defined relative to a plane that contains the galactic center and the Sun and
# approximates the galactic plane.
Gal.Pole,GPol,ICRS,12,51,36.7151981,27,06,11.193172,0.0,0.0,0.0,0.0,0.0,0,0
# Old Galactic Pole IAU 1958 relative to ICRS according to the same publication p. 7
Gal.Pole IAU1958,GP1958,ICRS,12,51,26.27469,27,07,41.7087,0.0,0.0,0.0,0.0,0.0,0,0
# Old Galactic Pole relative to ICRS according to the same publication p. 7
Gal.Pole IAU1958,GP1958,ICRS,12,51,26.27469,27,07,41.7087,0.0,0.0,0.0,0.0,0.0,0,0
# Pole of true galactic plane, calculated by DK
Gal.Plane Pole,GPPlan,ICRS,12,51,5.731104,27,10,39.554849,0.0,0.0,0.0,0.0,0.0,0,0
# The following "object" played an important role in 2011 and 2017 dooms day predictions,
# as well as in some conspiration theories. It consists of the infrared objects
# IRAS 13458-0823 and IRAS 13459-0812. Central point measured by DK.
Infrared Dragon,IDrag, ICRS,13,48,0.0,-9,0,0.0,0,0,0,0,0.0, 19, 477
```

[swe_fixstar()]{.fn}, [swe_fixstar_ut()]{.fn} and [swe_fixstar_mag()]{.fn}
search the star file line by line in each call, except for the star of
the last call; stars near the top of the file are found faster, and you
may move the stars you use most to the top. [swe_fixstar2()]{.fn},
[swe_fixstar2_ut()]{.fn} and [swe_fixstar2_mag()]{.fn} load all stars at the
first call and find each star by binary search, so the speed is the same
for all stars; they are faster for programs that compute many stars.

The return array contains distances and []{#Hlk477863706 .anchor}daily motions of the stars.

Distances are given in AU. To convert them from AU to lightyears or
parsec, please use the following defines, which are located in
[swephexp.h]{.file}:

```
#define SE_AUNIT_TO_LIGHTYEAR (1.0/63241.077088071)
#define SE_AUNIT_TO_PARSEC (1.0/206264.8062471)
```

The daily motions of the fixed stars contain components of precession,
nutation, aberration, parallax and the proper motions of the stars.

## 6.3 swe_fixstar2_mag(), swe_fixstar_mag()

```
int32 swe_fixstar_mag(
  char *star,
  double* mag,
  char* serr);
int32 swe_fixstar2_mag(
  char *star,
  double* mag,
  char* serr);
```

Function calculates the magnitude of a fixed star. The function returns
OK or `ERR`. The magnitude value is returned in the parameter `mag`.

For the definition and use of the parameter `star` see function
[swe_fixstar()]{.fn}. The parameter `serr` and is, as usually, an error
string pointer.

The new function [swe_fixstar2_mag()]{.fn} (since SE 2.07) is more
efficient if great numbers of fixed stars are calculated.

Strictly speaking, the magnitudes returned by this function are valid
for the year 2000 only. Variations in brightness due to the star's
variability or due to the increase or decrease of the star's distance
cannot be taken into account. With stars of constant absolute magnitude,
the change in brightness can be ignored for the historical period. E.g.
the current magnitude of Sirius is -1.46. In 3000 BCE it was -1.44.

# 7 Apsides and nodes, Kepler elements and orbital periods

## 7.1 swe_nod_aps_ut() and swe_nod_aps()

The functions [swe_nod_aps_ut()]{.fn} and [swe_nod_aps()]{.fn} compute
planetary nodes and apsides (perihelia, aphelia, second focal points of
the orbital ellipses). Both functions do exactly the same except that
they expect a different time parameter (cf. [swe_calc_ut()]{.fn} and
[swe_calc()]{.fn}).

The definitions are:

[]{#Hlk477325741}[]{#Hlk477325759}

```
int32 swe_nod_aps_ut(
  double tjd_ut, // Julian day number in UT
  int32 ipl, // planet number
  int32 iflag, // flag bits
  int32 method, // method, see explanations below
  double *xnasc, // array of 6 double for ascending node
  double *xndsc, // array of 6 double for descending node
  double *xperi, // array of 6 double for perihelion
  double *xaphe, // array of 6 double for aphelion
  char *serr); // character string to contain error messages, 256 chars
int32 swe_nod_aps(
  double tjd_et, // Julian day number in TT
  int32 ipl,
  int32 iflag,
  int32 method,
  double *xnasc,
  double *xndsc,
  double *xperi,
  double *xaphe,
  char *serr);
```

The parameter `iflag` allows the same specifications as with the function
[swe_calc_ut()]{.fn}. I.e., it contains the Ephemeris flag, the
heliocentric, topocentric, speed, nutation flags etc. etc.
With `SEFLG_J2000` the nodes are those on the ecliptic of date, given in
J2000 coordinates (their latitude is not 0). For the node on the J2000
ecliptic use [swe_get_orbital_elements()]{.fn}.

The parameter []{#Hlk477836150 .anchor}method tells the function what
kind of nodes or apsides are required:

```
#define SE_NODBIT_MEAN 1
```

*Mean* nodes and apsides are calculated for the bodies that have them,
i.e. for the Moon and the planets Mercury -- Neptune, osculating ones
for Pluto and the asteroids. This is the default method, also used if
method=0.

```
#define SE_NODBIT_OSCU 2
```

Osculating nodes and apsides are calculated for all bodies.

```
#define SE_NODBIT_OSCU_BAR 4
```

Osculating nodes and apsides are calculated for all bodies. With planets
beyond Jupiter, the nodes and apsides are calculated from *barycentric*
positions and speed. Cf. the explanations in swisseph3.pdf.

If this bit is combined with `SE_NODBIT_MEAN`, mean values are given for
the planets Mercury - Neptune.

```
#define SE_NODBIT_FOPOINT 256
```

The second focal point of the orbital ellipse is computed and returned
in the array of the aphelion. This bit can be combined with any other
bit.

## 7.2 swe_get_orbital_elements() (Kepler elements and orbital data)

This function calculates osculating elements (Kepler elements) and
orbital periods for a planet, the Earth-Moon barycenter, or an asteroid.
The elements are calculated relative to the mean ecliptic J2000.

The elements define the orbital ellipse under the premise that it is a
two-body system and there are no perturbations from other celestial
bodies. The resulting elements are particularly bad for the Moon, which
is strongly perturbed by the Sun. It is not recommended to calculate
ephemerides using Kepler elements.

Important: This function should not be used for ephemerides of the
perihelion or aphelion of a planet. Note that when the position of a
perihelion is calculated using [swe_get_orbital_elements()]{.fn}, this position
is **not** measured on the ecliptic, but on the orbit of the planet
itself, thus it is **not** an ecliptic position. Also note that the
positions of the nodes are always calculated relative to the mean
equinox 2000 and never precessed to the ecliptic or equator of date. For
ecliptic positions of a perihelion or aphelion or a node, you should use
the function [swe_nod_aps()]{.fn} or [swe_nod_aps_ut()]{.fn}.

```
int32 swe_get_orbital_elements(
  double tjd_et, // Terrestrial Time TT
  int32 ipl,
  int32 iflag,
  double *dret,
  char *serr);
/* Function calculates osculating orbital elements (Kepler elements) of a planet
* or asteroid or the EMB. The function returns error,
* if called for the Sun, the lunar nodes, or the apsides.
*
* Input parameters:
* tjd_et Julian day number, in TT (ET)
* ipl object number
* iflag can contain
* - ephemeris flag: SEFLG_JPLEPH, SEFLG_SWIEPH,
* - center:
* Sun: SEFLG_HELCTR (assumed as default) or
* SS Barycentre: SEFLG_BARYCTR (rel. to solar system barycentre)
* (only possible for planets beyond Jupiter)
* For elements of the Moon, the calculation is geocentric.
* - sum all masses inside the orbit to be computed (method
* of Astronomical Almanac):
* SEFLG_ORBEL_AA
* - reference ecliptic: SEFLG_J2000;
* if missing, mean ecliptic of date is chosen (still not implemented)
*
* output parameters:
* dret[] array of return values, declare as dret[50]
* dret[0] semimajor axis (a)
* dret[1] eccentricity (e)
* dret[2] inclination (in)
* dret[3] longitude of ascending node (upper case omega OM)
* dret[4] argument of periapsis (lower case omega om)
* dret[5] longitude of periapsis (peri)
* dret[6] mean anomaly at epoch (M0)
* dret[7] true anomaly at epoch (N0)
* dret[8] eccentric anomaly at epoch (E0)
* dret[9] mean longitude at epoch (LM)
* dret[10] sidereal orbital period in tropical years
* dret[11] mean daily motion
* dret[12] tropical period in years
* dret[13] synodic period in days,
* negative, if inner planet (Venus, Mercury, Aten asteroids) or Moon
* dret[14] time of perihelion passage
* dret[15] perihelion distance
* dret[16] aphelion distance
*/
```

## 7.3 swe_orbit_max_min_true_distance()

This function calculates the maximum possible distance, the minimum
possible distance, and the current true distance of a planet, the EMB,
or an asteroid. The calculation can be done either heliocentrically or
geocentrically. With heliocentric calculations, it is based on the
momentary Kepler ellipse of the planet. With geocentric calculations, it
is based on the Kepler ellipses of the planet and the EMB. The
geocentric calculation is rather expensive.

```
int32 swe_orbit_max_min_true_distance(
  double tjd_et,
  int32 ipl,
  int32 iflag,
  double *dmax,
  double *dmin,
  double *dtrue,
  char *serr);
/* Input:
* tjd_et epoch
* ipl planet number
* iflag ephemeris flag and optional heliocentric flag (SEFLG_HELCTR)
*
* output:
* dmax maximum distance (pointer to double)
* dmin minimum distance (pointer to double)
* dtrue true distance (pointer to double)
* serr error string
*/
```

# 8 Eclipses, risings, settings, meridian transits, planetary phenomena

There are the following functions for eclipse and occultation
calculations.

Solar eclipses:

-   [swe_sol_eclipse_when_loc]{.fn}(`tjd`\...) finds the next eclipse for a
    given geographic position;

-   [swe_sol_eclipse_when_glob]{.fn}(`tjd`\...) finds the next eclipse
    globally;

-   [swe_sol_eclipse_where()]{.fn} finds the geographic location of a solar
    eclipse for a given `tjd`;

-   [swe_sol_eclipse_how()]{.fn} computes attributes of a solar eclipse for
    a given `tjd`, geographic longitude, latitude and height.

Occultations of planets by the moon:

These functions can also be used for solar eclipses. But they are
slightly less efficient.

-   [swe_lun_occult_when_loc]{.fn}(`tjd`\...) finds the next occultation for
    a body and a given geographic position;

-   [swe_lun_occult_when_glob]{.fn}(`tjd`\...) finds the next occultation of
    a given body globally;

-   [swe_lun_occult_where()]{.fn} finds the geographic location of an
    occultation for a given `tjd`.

Lunar eclipses:

-   [swe_lun_eclipse_when_loc]{.fn}(`tjd`\...) finds the next lunar eclipse
    for a given geographic position;

-   [swe_lun_eclipse_when]{.fn}(`tjd`\...) finds the next lunar eclipse;

-   [swe_lun_eclipse_how()]{.fn} computes the attributes of a lunar eclipse
    for a given `tjd`.

Risings, settings, and meridian transits of planets and stars:

-   [swe_rise_trans()]{.fn};

-   [swe_rise_trans_true_hor()]{.fn} returns rising and setting times for a
    local horizon with altitude != 0.

Planetary phenomena:

-   [swe_pheno_ut()]{.fn} and [swe_pheno()]{.fn} compute phase angle, phase,
    elongation, apparent diameter, and apparent magnitude of the Sun,
    the Moon, all planets and asteroids.

## 8.1 Example of a typical eclipse calculation

Find the next total eclipse, calculate the geographical position where
it is maximal and the four contacts for that position (for a detailed
explanation of all eclipse functions see the next chapters):

```
double tret[10], attr[20], geopos[10];
char serr[255];
int32 whicheph = 0; /* default ephemeris */
double tjd_start = 2451545; /* Julian day number for 1 Jan 2000 */
int32 ifltype = SE_ECL_TOTAL | SE_ECL_CENTRAL | SE_ECL_NONCENTRAL;
/* find next eclipse anywhere on Earth */
eclflag = swe_sol_eclipse_when_glob(tjd_start, whicheph, ifltype, tret, 0, serr);
if (eclflag == ERR)
return ERR;
/* the time of the greatest eclipse has been returned in tret[0];
* now we can find geographical position of the eclipse maximum */
tjd_start = tret[0];
eclflag = swe_sol_eclipse_where(tjd_start, whicheph, geopos, attr, serr);
if (eclflag == ERR)
return ERR;
/* the geographical position of the eclipse maximum is in geopos[0] and geopos[1];
* now we can calculate the four contacts for this place. The start time is chosen
* a day before the maximum eclipse: */
tjd_start = tret[0] - 1;
eclflag = swe_sol_eclipse_when_loc(tjd_start, whicheph, geopos, tret, attr, 0, serr);
if (eclflag == ERR)
return ERR;
/* now tret[] contains the following values:
* tret[0] = time of greatest eclipse (Julian day number)
* tret[1] = first contact
* tret[2] = second contact
* tret[3] = third contact
* tret[4] = fourth contact */
```

## 8.2 swe_sol_eclipse_when_loc()

To find the next eclipse for a given geographic position, use
[swe_sol_eclipse_when_loc()]{.fn}.

[]{#Hlk477326105}

```
int32 swe_sol_eclipse_when_loc(
  double tjd_start, /* start date for search, Jul. day UT */
  int32 ifl, /* ephemeris flag */
  double *geopos, /* 3 doubles for geographic lon, lat, height.
  * eastern longitude is positive,
  * western longitude is negative,
  * northern latitude is positive,
  * southern latitude is negative */
  double *tret, /* return array, 10 doubles, see below */
  double *attr, /* return array, 20 doubles, see below */
  AS_BOOL backward, /* TRUE, if backward search */
  char *serr); /* return error string */
```

> The function returns:

```
/* retflag -1 (ERR) on error (e.g. if swe_calc() for sun or moon fails)
SE_ECL_TOTAL or SE_ECL_ANNULAR or SE_ECL_PARTIAL
SE_ECL_VISIBLE,
SE_ECL_MAX_VISIBLE,
SE_ECL_1ST_VISIBLE, SE_ECL_2ND_VISIBLE
SE_ECL_3ST_VISIBLE, SE_ECL_4ND_VISIBLE
tret[0] time of maximum eclipse
tret[1] time of first contact
tret[2] time of second contact
tret[3] time of third contact
tret[4] time of forth contact
tret[5] time of sunrise between first and forth contact
tret[6] time of sunset between first and forth contact
attr[0] fraction of solar diameter covered by moon;
with total/annular eclipses, it results in magnitude acc. to IMCCE.
attr[1] ratio of lunar diameter to solar one (lunar radius of the umbra)
attr[2] fraction of solar disc covered by moon (obscuration);
        with total eclipses the ratio of the disc areas (more than 1)
attr[3] diameter of core shadow in km
attr[4] azimuth of sun at tjd
attr[5] true altitude of sun above horizon at tjd
attr[6] apparent altitude of sun above horizon at tjd
attr[7] elongation of moon in degrees
attr[8] magnitude acc. to NASA, as in its catalogs:
        = attr[1] for annular and total eclipses, if central;
        else the fraction of solar diameter covered (about attr[0])
attr[9] saros series number (if available; otherwise -99999999)
attr[10] saros series member number (if available; otherwise -99999999)
*/
```

**Lunar radius.** As in NASA's eclipse catalogs (Espenak, Meeus:
k = 0.2725076 and 0.2722810), the umbral quantities of solar eclipses use
0.99916 times the lunar radius of 1738.15 km: the type (total, annular,
hybrid; central or not), `attr[1]`, the core shadow `attr[3]`, the times
of totality, and the 2nd and 3rd contacts. The penumbral ones use the full
radius: `attr[0]`, `attr[2]`, and the 1st and 4th contacts. `attr[8]` is
NASA's magnitude: for a central total or annular eclipse the ratio
`attr[1]`, else the fraction of the solar diameter covered, computed with
both radii (Besselian elements). The types of all 687 solar eclipses
1901 - 2200 agree with NASA's catalogs, and `attr[8]` agrees with NASA's
magnitudes within 0.00012. Occultations use the same radii (total phase,
`attr[1]`, `attr[3]`, 2nd and 3rd contacts with the smaller one). (SE2: only the 2nd and 3rd contacts use the
smaller radius; `attr[8]` is `attr[0]` or `attr[1]`.)

## 8.3 swe_sol_eclipse_when_glob()

To find the next eclipse globally:

[]{#Hlk477326215}

```
int32 swe_sol_eclipse_when_glob(
  double tjd_start, /* start date for search, Jul. day UT */
  int32 ifl, /* ephemeris flag */
  int32 ifltype, /* eclipse type wanted: SE_ECL_TOTAL etc. or 0, if any eclipse type */
  double *tret, /* return array, 10 doubles, see below */
  AS_BOOL backward, /* TRUE, if backward search */
  char *serr); /* return error string */
```

This function requires the time parameter `tjd_start` in *Universal Time*
and also yields the return values (`tret[]`) in UT. For conversions
between TT and UT, use the function [swe_deltat()]{.fn}.

Note: An implementation of this function with parameters in Terrestrial
Time (TT/ET) would have been possible. The question when the next solar
eclipse will happen anywhere on Earth is independent of the rotational
position of the Earth and therefore independent of Delta T. However, the
function is often used in combination with other eclipse functions (see
example below), for which input and output in TT makes no sense, because
they concern local circumstances of an eclipse and therefore *are*
dependent on the rotational position of the Earth. For this reason, UT
has been chosen for the time parameters of all eclipse functions.

`ifltype` specifies the eclipse type wanted. It can be a combination of
the following bits (see [swephexp.h]{.file}):

```
#define SE_ECL_CENTRAL 1
#define SE_ECL_NONCENTRAL 2
#define SE_ECL_TOTAL 4
#define SE_ECL_ANNULAR 8
#define SE_ECL_PARTIAL 16
#define SE_ECL_ANNULAR_TOTAL 32
```

Recommended values for `ifltype`:

```
/* search for any eclipse, no matter which type */
ifltype = 0;
/* search a total eclipse; note: non-central total eclipses are very rare */
ifltype = SE_ECL_TOTAL | SE_ECL_CENTRAL | SE_ECL_NONCENTRAL;
/* search an annular eclipse */
ifltype = SE_ECL_ANNULAR | SE_ECL_CENTRAL | SE_ECL_NONCENTRAL;
/* search an annular-total (hybrid) eclipse */
ifltype_ = SE_ECL_ANNULAR_TOTAL | SE_ECL_CENTRAL | SE_ECL_NONCENTRAL;
/* search a partial eclipse */
ifltype = SE_ECL_PARTIAL;
```

If your code does not work, please study the sample code in [swetest.c]{.file}.

The function returns:

```
/* retflag -1 (ERR) on error (e.g. if swe_calc() for sun or moon fails)
Otherwise SE_ECL_TOTAL or SE_ECL_ANNULAR or SE_ECL_PARTIAL or SE_ECL_ANNULAR_TOTAL
SE_ECL_CENTRAL
SE_ECL_NONCENTRAL
tret[0] time of maximum eclipse
tret[1] time, when eclipse takes place at local apparent noon
tret[2] time of eclipse begin
tret[3] time of eclipse end
tret[4] time of totality begin
tret[5] time of totality end
tret[6] time of center line begin
tret[7] time of center line end
tret[8] time when annular-total eclipse becomes total, not implemented so far
tret[9] time when annular-total eclipse becomes annular again, not implemented so far
```

**declare as `tret[10]` at least!**

```
*/
```

## 8.4 swe_sol_eclipse_how ()

To calculate the attributes of an eclipse for a given geographic
position and time:

[]{#Hlk477326421}

```
int32 swe_sol_eclipse_how(
  double tjd_ut, /* time, Jul. day UT */
  int32 ifl, /* ephemeris flag */
  double *geopos /* geogr. longitude, latitude, height above sea.
  * eastern longitude is positive,
  * western longitude is negative,
  * northern latitude is positive,
  * southern latitude is negative */
  double *attr, /* return array, 20 doubles, see below */
  char *serr); /* return error string */
/* retflag -1 (ERR) on error (e.g. if swe_calc() for sun or moon fails)
SE_ECL_TOTAL or SE_ECL_ANNULAR or SE_ECL_PARTIAL
0, if no eclipse is visible at geogr. position.
attr[0] fraction of solar diameter covered by moon;
with total/annular eclipses, it results in magnitude acc. to IMCCE.
attr[1] ratio of lunar diameter to solar one (lunar radius of the umbra, see 8.2)
attr[2] fraction of solar disc covered by moon (obscuration);
        with total eclipses the ratio of the disc areas (more than 1)
attr[3] diameter of core shadow in km
attr[4] azimuth of sun at tjd
attr[5] true altitude of sun above horizon at tjd
attr[6] apparent altitude of sun above horizon at tjd
attr[7] elongation of moon in degrees
attr[8] magnitude acc. to NASA, as in its catalogs (see 8.2):
        = attr[1] for annular and total eclipses, if central;
        else the fraction of solar diameter covered (about attr[0])
attr[9] saros series number (if available; otherwise -99999999)
attr[10] saros series member number (if available; otherwise -99999999) */
```

## 8.5 swe_sol_eclipse_where ()

This function can be used to find out the geographic position, where,
for a given time, a central eclipse is central or where a non-central
eclipse is maximal.

If you want to []{#Hlk477837327 .anchor}draw the eclipse path of a
total or annular eclipse on a map, first compute the start and end time
of the total or annular phase with [swe_sol_eclipse_when_glob()]{.fn}, then
call [swe_sol_eclipse_how()]{.fn} for several time intervals to get
geographic positions on the central path. The northern and southern
limits of the []{#Hlk477837444 .anchor}umbra and penumbra are not
implemented yet.

[]{#Hlk477326645}

```
int32 swe_sol_eclipse_where(
  double tjd_ut, /* time, Jul. day UT */
  int32 ifl, /* ephemeris flag */
  double *geopos, /* return array, 2 doubles, geo. long. and lat.
  * eastern longitude is positive,
  * western longitude is negative,
  * northern latitude is positive,
  * southern latitude is negative */
  double *attr, /* return array, 20 doubles, see below */
  char *serr); /* return error string */
```

The function returns:

```
/* -1 (ERR) on error (e.g. if swe_calc() for sun or moon fails)
0 if there is no solar eclipse at tjd
SE_ECL_TOTAL
SE_ECL_ANNULAR
SE_ECL_TOTAL | SE_ECL_CENTRAL
SE_ECL_TOTAL | SE_ECL_NONCENTRAL
SE_ECL_ANNULAR | SE_ECL_CENTRAL
SE_ECL_ANNULAR | SE_ECL_NONCENTRAL
SE_ECL_PARTIAL
geopos[0]: geographic longitude of central line
geopos[1]: geographic latitude of central line
  not implemented so far:
geopos[2]: geographic longitude of northern limit of umbra
geopos[3]: geographic latitude of northern limit of umbra
geopos[4]: geographic longitude of southern limit of umbra
geopos[5]: geographic latitude of southern limit of umbra
geopos[6]: geographic longitude of northern limit of penumbra
geopos[7]: geographic latitude of northern limit of penumbra
geopos[8]: geographic longitude of southern limit of penumbra
geopos[9]: geographic latitude of southern limit of penumbra
  eastern longitudes are positive,
  western longitudes are negative,
  northern latitudes are positive,
  southern latitudes are negative
attr[0] fraction of solar diameter covered by the moon
attr[1] ratio of lunar diameter to solar one (lunar radius of the umbra, see 8.2)
attr[2] fraction of solar disc covered by moon (obscuration);
        with total eclipses the ratio of the disc areas (more than 1)
attr[3] diameter of core shadow in km
attr[4] azimuth of sun at tjd
attr[5] true altitude of sun above horizon at tjd
attr[6] apparent altitude of sun above horizon at tjd
attr[7] angular distance of moon from sun in degrees
attr[8] magnitude acc. to NASA, as in its catalogs (see 8.2)
attr[9] saros series number (if available; otherwise -99999999)
attr[10] saros series member number (if available; otherwise -99999999)
```

**declare as `attr[20]`!**

```
*/
```

## 8.6 swe_lun_occult_when_loc()

To find the next occultation of a planet or star by the moon for a given
location, use [swe_lun_occult_when_loc()]{.fn}.

The same function can also be used for local solar eclipses instead of
[swe_sol_eclipse_when_loc()]{.fn}, but is less efficient.

```
/* Same declaration as swe_sol_eclipse_when_loc().
* In addition:
* int32 ipl planet number of occulted body
* char* starname name of occulted star. Must be NULL or "", if a planetary
* occultation is to be calculated. For use of this field, see swe_fixstar().
* int32 ifl ephemeris flag. If you want to have only one conjunction
* of the moon with the body tested, add the following flag:
* backward |= SE_ECL_ONE_TRY. If this flag is not set,
* the function will search for an occultation until it
* finds one. For bodies with ecliptical latitudes > 5,
* the function may search unsuccessfully until it reaches
* the end of the ephemeris.
*/
int32 swe_lun_occult_when_loc(
  double tjd_start, /* start date for search, Jul. day UT */
  int32 ipl, /* planet number */
  char* starname, /* star name, must be NULL or "" if not a star */
  int32 ifl, /* ephemeris flag */
  double *geopos, /* 3 doubles for geogr. longitude, latitude, height above sea.
  * eastern longitude is positive,
  * western longitude is negative,
  * northern latitude is positive,
  * southern latitude is negative */
  double *tret, /* return array, 10 doubles, see below */
  double *attr, /* return array, 20 doubles, see below */
  AS_BOOL backward, /* TRUE, if backward search */
  char *serr); /* return error string */
```

Occultations of some stars may be very rare or do not occur at all.
Usually the function searches an event until it finds one or reaches the
end of the ephemeris. In order to avoid endless loops, the function can
be called with the flag `SE_ECL_ONE_TRY` added to the parameter
`backward`: `backward` \|= `SE_ECL_ONE_TRY` (not to `ifl`, where this bit
means `SEFLG_TOPOCTR`). If called with this flag, the function searches the next date when the Moon is in
conjunction with the object and finds out whether it is an occultation.
The function does not check any other conjunctions in the future or
past.

-   If the return value is > 0, there is an occultation and `tret` and
    `attr` contain the information about it;

-   If the return value is = 0, there is no occupation; `tret[0]`
    contains the date of closest conjunction;

-   If the return value is = -1, there is an error.

In order to find events in a particular time range (`tjd_start` \< `tjd` \<
`tjd_stop`), you can write a loop and call the function as long as date
`tjd` \< `tjd_stop`. After each call, increase the `tjd` = `tret[0]` + 2.

If you have a set of stars or planets for which you want to find
occultations for the same time range, you have to run the same loop for
each of these object. If the events have to be listed in chronological
order, you have to sort them before output.

The function returns:

```
/* retflag
-1 (ERR) on error (e.g. if swe_calc() for sun or moon fails)
0 (if no occultation/no eclipse found)
SE_ECL_TOTAL or SE_ECL_ANNULAR or SE_ECL_PARTIAL
SE_ECL_VISIBLE,
SE_ECL_MAX_VISIBLE,
SE_ECL_1ST_VISIBLE, SE_ECL_2ND_VISIBLE
SE_ECL_3ST_VISIBLE, SE_ECL_4ND_VISIBLE
These return values (except the SE_ECL_ANNULAR) also appear with occultations.
tret[0] time of maximum eclipse
tret[1] time of first contact
tret[2] time of second contact
tret[3] time of third contact
tret[4] time of forth contact
tret[5] time of sunrise between first and forth contact (not implemented so far)
tret[6] time of sunset between first and forth contact (not implemented so far)
attr[0] fraction of solar diameter covered by moon (magnitude)
attr[1] ratio of lunar diameter to solar one
attr[2] fraction of solar disc covered by moon (obscuration);
        with total eclipses the ratio of the disc areas (more than 1)
attr[3] diameter of core shadow in km
attr[4] azimuth of sun at tjd
attr[5] true altitude of sun above horizon at tjd
attr[6] apparent altitude of sun above horizon at tjd
attr[7] elongation of moon in degrees
*/
```

## 8.7 swe_lun_occult_when_glob()

To find the next occultation of a planet or star by the moon globally
(not for a particular geographic location), use
[swe_lun_occult_when_glob()]{.fn}.

The same function can also be used for global solar eclipses instead of
[swe_sol_eclipse_when_glob()]{.fn}, but is less efficient.

```
/* Same declaration as swe_sol_eclipse_when_glob().
* In addition:
* int32 ipl planet number of occulted body
* char* starname name of occulted star. Must be NULL or "", if a planetary
* occultation is to be calculated. For use of this field,
* see swe_fixstar().
* int32 ifl ephemeris flag. If you want to have only one conjunction
* of the moon with the body tested, add the following flag:
* backward |= SE_ECL_ONE_TRY. If this flag is not set,
* the function will search for an occultation until it
* finds one. For bodies with ecliptical latitudes > 5,
* the function may search successlessly until it reaches
* the end of the ephemeris.
*/
int32 swe_lun_occult_when_glob(
  double tjd_start, /* start date for search, Jul. day UT */
  int32 ipl, /* planet number */
  char* starname, /* star name, must be NULL or "" if not a star */
  int32 ifl, /* ephemeris flag */
  int32 ifltype, /* eclipse type wanted */
  double *tret, /* return array, 10 doubles, see below */
  AS_BOOL backward, /* TRUE, if backward search */
  char *serr); /* return error string */
```

An explanation of `backward` \|= `SE_ECL_ONE_TRY` is given above in paragraph
about the function [swe_lun_occult_when_loc()]{.fn}.

The function returns:

```
/* retflag
-1 (ERR) on error (e.g. if swe_calc() for sun or moon fails)
0 (if no occultation / eclipse has been found)
SE_ECL_TOTAL or SE_ECL_ANNULAR or SE_ECL_PARTIAL or SE_ECL_ANNULAR_TOTAL
SE_ECL_CENTRAL
SE_ECL_NONCENTRAL
tret[0] time of maximum eclipse
tret[1] time, when eclipse takes place at local apparent noon
tret[2] time of eclipse begin
tret[3] time of eclipse end
tret[4] time of totality begin
tret[5] time of totality end
tret[6] time of center line begin
tret[7] time of center line end
tret[8] time when annular-total eclipse becomes total not implemented so far
tret[9] time when annular-total eclipse becomes annular again not implemented so far
```

**declare as `tret[10]` at least!**

```
*/
```

## 8.8 swe_lun_occult_where ()

Similar to [swe_sol_eclipse_where()]{.fn}, this function can be used to
find out the geographic position, where, for a given time, a central
eclipse is central or where a non-central eclipse is maximal. With
occultations, it tells us, at which geographic location the occulted
body is in the middle of the lunar disc or closest to it. Because
occultations are always visible from a very large area, this is not very
interesting information. However, it may become more interesting as soon
as the limits of the umbra (and penumbra) will be implemented.

```
int32 swe_lun_occult_where(
  double tjd_ut, /* time, Jul. day UT */
  int32 ipl, /* planet number */
  char* starname, /* star name, must be NULL or "" if not a star */
  int32 ifl, /* ephemeris flag */
  double *geopos, /* return array, 2 doubles, geo. long. and lat.
  * eastern longitude is positive,
  * western longitude is negative,
  * northern latitude is positive,
  * southern latitude is negative */
  double *attr, /* return array, 20 doubles, see below */
  char *serr); /* return error string */
```

The function returns:

```
/* -1 (ERR) on error (e.g. if swe_calc() for sun or moon fails)
0 if there is no solar eclipse (occultation) at tjd
SE_ECL_TOTAL
SE_ECL_ANNULAR
SE_ECL_TOTAL | SE_ECL_CENTRAL
SE_ECL_TOTAL | SE_ECL_NONCENTRAL
SE_ECL_ANNULAR | SE_ECL_CENTRAL
SE_ECL_ANNULAR | SE_ECL_NONCENTRAL
SE_ECL_PARTIAL
geopos[0]: geographic longitude of central line
geopos[1]: geographic latitude of central line
not implemented so far:
geopos[2]: geographic longitude of northern limit of umbra
geopos[3]: geographic latitude of northern limit of umbra
geopos[4]: geographic longitude of southern limit of umbra
geopos[5]: geographic latitude of southern limit of umbra
geopos[6]: geographic longitude of northern limit of penumbra
geopos[7]: geographic latitude of northern limit of penumbra
geopos[8]: geographic longitude of southern limit of penumbra
geopos[9]: geographic latitude of southern limit of penumbra
eastern longitudes are positive,
western longitudes are negative,
northern latitudes are positive,
southern latitudes are negative
attr[0] fraction of object's diameter covered by moon (magnitude)
attr[1] ratio of lunar diameter to object's diameter
attr[2] fraction of object's disc covered by moon (obscuration);
        with total occultations the ratio of the disc areas (more than 1)
attr[3] diameter of core shadow in km
attr[4] azimuth of object at tjd
attr[5] true altitude of object above horizon at tjd
attr[6] apparent altitude of object above horizon at tjd
attr[7] angular distance of moon from object in degrees
```

**declare as `attr[20]`!**

```
*/
```

## 8.9 swe_lun_eclipse_when_loc ()

To find the next lunar eclipse observable from a given geographic
position:

```
int32 swe_lun_eclipse_when_loc(
  double tjd_start, /* start date for search, Jul. day UT */
  int32 ifl, /* ephemeris flag */
  double *geopos, /* 3 doubles for geogr. longitude, latitude, height above sea.
  * eastern longitude is positive,
  * western longitude is negative,
  * northern latitude is positive,
  * southern latitude is negative */
  double *tret, /* return array, 10 doubles, see below */
  double *attr, /* return array, 20 doubles, see below */
  AS_BOOL backward, /* TRUE, if backward search */
  char *serr); /* return error string */
```

If your code does not work, please study the sample code in [swetest.c]{.file}.

The function returns:

```
/* retflag SE_ECL_TOTAL or SE_ECL_PENUMBRAL or SE_ECL_PARTIAL
*
* tret[0] time of maximum eclipse
* tret[1] -
* tret[2] time of partial phase begin (indices consistent with solar eclipses)
* tret[3] time of partial phase end
* tret[4] time of totality begin
* tret[5] time of totality end
* tret[6] time of penumbral phase begin
* tret[7] time of penumbral phase end
* tret[8] time of moonrise, if it occurs during the eclipse
* tret[9] time of moonset, if it occurs during the eclipse
*
* attr[0] umbral magnitude at tjd
* attr[1] penumbral magnitude
* attr[4] azimuth of moon at tjd
* attr[5] true altitude of moon above horizon at tjd
* attr[6] apparent altitude of moon above horizon at tjd
* attr[7] distance of moon from opposition in degrees
* attr[8] umbral magnitude at tjd (= attr[0])
* attr[9] saros series number (if available; otherwise -99999999)
* attr[10] saros series member number (if available; otherwise -99999999) */
```

## 8.10 swe_lun_eclipse_when ()

To find the next lunar eclipse globally:

[]{#Hlk477326807}

```
int32 swe_lun_eclipse_when(
  double tjd_start, /* start date for search, Jul. day UT */
  int32 ifl, /* ephemeris flag */
  int32 ifltype, /* eclipse type wanted: SE_ECL_TOTAL etc. or 0, if any eclipse type */
  double *tret, /* return array, 10 doubles, see below */
  AS_BOOL backward, /* TRUE, if backward search */
  char *serr); /* return error string */
```

Recommended values for `ifltype`:

```
/* search for any lunar eclipse, no matter which type */
ifltype = 0;
/* search a total lunar eclipse */
ifltype = SE_ECL_TOTAL;
/* search a partial lunar eclipse */
ifltype = SE_ECL_PARTIAL;
/* search a penumbral lunar eclipse */
ifltype = SE_ECL_PENUMBRAL;
```

If your code does not work, please study the sample code in [swetest.c]{.file}.

The function returns:

```
/* retflag -1 (ERR) on error (e.g. if swe_calc() for sun or moon fails)
SE_ECL_TOTAL or SE_ECL_PENUMBRAL or SE_ECL_PARTIAL
tret[0] time of maximum eclipse
tret[1] -
tret[2] time of partial phase begin (indices consistent with solar eclipses)
tret[3] time of partial phase end
tret[4] time of totality begin
tret[5] time of totality end
tret[6] time of penumbral phase begin
tret[7] time of penumbral phase end
*/
```

## 8.11 swe_lun_eclipse_how ()

This function computes the attributes of a lunar eclipse at a given
time:

[]{#Hlk477326863}

```
int32 swe_lun_eclipse_how(
  double tjd_ut, /* time, Jul. day UT */
  int32 ifl, /* ephemeris flag */
  double *geopos, /* input array, geopos, geolon, geoheight
  * eastern longitude is positive,
  * western longitude is negative,
  * northern latitude is positive,
  * southern latitude is negative */
  double *attr, /* return array, 20 doubles, see below */
  char *serr); /* return error string */
```

The function returns:

```
/* retflag -1 (ERR) on error (e.g. if swe_calc() for sun or moon fails)
SE_ECL_TOTAL or SE_ECL_PENUMBRAL or SE_ECL_PARTIAL
0 if there is no eclipse
attr[0] umbral magnitude at tjd
attr[1] penumbral magnitude
attr[4] azimuth of moon at tjd. Not implemented so far
attr[5] true altitude of moon above horizon at tjd. Not implemented so far
attr[6] apparent altitude of moon above horizon at tjd. Not implemented so far
attr[7] distance of moon from opposition in degrees
attr[8] eclipse magnitude (= attr[0])
attr[9] saros series number (if available; otherwise -99999999)
attr[10] saros series member number (if available; otherwise -99999999)
```

**declare as `attr[20]` at least!**

```
*/
```

## 8.12 swe_rise_trans() and swe_rise_trans_true_hor() (risings, settings, meridian transits)

The function [swe_rise_trans()]{.fn} computes the times of rising, setting
and meridian transits for all planets, asteroids, the moon, and the
fixed stars. The function [swe_rise_trans_true_hor()]{.fn} does the same
for a local horizon that has an altitude != 0.

The function returns a rising time of an object:

-   if at `t0` the object is below the horizon and a rising takes place
    before the next culmination of the object;

-   if at `t0` the object is above the horizon and a rising takes place
    between the next lower and upper culminations of the object.

And it returns a setting time of an object,

-   if at `t0` the object is above the horizon and a setting takes place
    before the next lower culmination of the object;

-   if at `t0` the object is below the horizon and a setting takes place
    between the next upper and lower culminations.

Note, "culmination" does not mean meridian transit, especially not with
the Sun, Moon, and planets. The culmination of a moving body with
changing declination does not take place exactly on the meridian but
shortly before or after the meridian transit. In polar regions, it even
happens that the moon \"rises\" shortly after the culmination, on the
west side of the meridian. I. e., the upper limb of its disk will become
visible for a short time. The function [swe_rise_trans()]{.fn} should catch
these cases.

Function definitions are as follows:

[]{#Hlk477327296}

```
int32 swe_rise_trans(
  double tjd_ut, /* search after this time (UT) */
  int32 ipl, /* planet number, if planet or moon */
  char *starname, /* star name, if star; must be NULL or empty, if ipl is used */
  int32 epheflag, /* ephemeris flag */
  int32 rsmi, /* integer specifying that rise, set, or one of the two meridian transits is wanted. see definition below */
  double *geopos, /* array of three doubles containing
  * geograph. long., lat., height of observer */
  double atpress /* atmospheric pressure in mbar/hPa */
  double attemp, /* atmospheric temperature in deg. C */
  double *tret, /* return address (double) for rise time etc. */
  char *serr); /* return address for error message */
int32 swe_rise_trans_true_hor(
  double tjd_ut, /* search after this time (UT) */
  int32 ipl, /* planet number, if planet or moon */
  char *starname, /* star name, if star; must be NULL or empty, if ipl is used */
  int32 epheflag, /* ephemeris flag */
  int32 rsmi, /* integer specifying that rise, set, or one of the two meridian transits is wanted. see definition below */
  double *geopos, /* array of three doubles containing
  * geograph. long., lat., height of observer */
  double atpress, /* atmospheric pressure in mbar/hPa */
  double attemp, /* atmospheric temperature in deg. C */
  double horhgt, /* height of local horizon in deg at the point where the body rises or sets */
  double *tret, /* return address (double) for rise time etc. */
  char *serr); /* return address for error message */
```

The second function has one additional parameter `horhgt` for the height
of the local horizon at the point where the body rises or sets.

The variable []{#Hlk477328165 .anchor}`rsmi` can have the following
values:

```
/* for swe_rise_trans() and swe_rise_trans_true_hor() */
#define SE_CALC_RISE 1
#define SE_CALC_SET 2
#define SE_CALC_MTRANSIT 4 /* upper meridian transit (southern for northern geo. latitudes) */
#define SE_CALC_ITRANSIT 8 /* lower meridian transit (northern, below the horizon) */
/* the following bits can be added (or'ed) to SE_CALC_RISE or SE_CALC_SET */
#define SE_BIT_DISC_CENTER 256 /* for rising or setting of disc center */
#define SE_BIT_DISC_BOTTOM 8192 /* for rising or setting of lower limb of disc */
#define SE_BIT_GEOCTR_NO_ECL_LAT 128 /* use geocentric (rather than topocentric) position of object and ignore its ecliptic latitude */
#define SE_BIT_NO_REFRACTION 512 /* if refraction is not to be considered */
#define SE_BIT_CIVIL_TWILIGHT 1024 /* in order to calculate civil twilight */
#define SE_BIT_NAUTIC_TWILIGHT 2048 /* in order to calculate nautical twilight */
#define SE_BIT_ASTRO_TWILIGHT 4096 /* in order to calculate astronomical twilight */
#define SE_BIT_FIXED_DISC_SIZE (16*1024) /* neglect the effect of distance on disc size */
#define SE_BIT_ASTROLOGICAL_RISING (SE_BIT_DISC_CENTER | SE_BIT_NO_REFRACTION)
#define SE_BIT_HINDU_RISING (SE_BIT_DISC_CENTER|SE_BIT_NO_REFRACTION|SE_BIT_GEOCTR_NO_ECL_LAT)
/* risings according to Hindu astrology */
```

-   `rsmi =` 0 will return risings.

The rising times depend on the atmospheric pressure and temperature.
[]{#Hlk477328180 .anchor}`atpress` expects the atmospheric pressure in
millibar (hectopascal); []{#Hlk477328191 .anchor}`attemp` the temperature
in degrees Celsius.

If `atpress` is given the value 0, the function estimates the pressure
from the geographical altitude given in `geopos[2]` and `attemp`. If
`geopos[2]` (altitude) is 0, `atpress` will be estimated for sea level.

Function return values are:

-   0 if a rising, setting or transit event was found;

-   -1 if an error occurred (usually an ephemeris problem);

-   -2 if a rising or setting event was not found because the object is
    circumpolar.

### 8.12.1 Sunrise in Astronomy and in Hindu Astrology

The astronomical sunrise is defined as the time when the upper limb of
the solar disk is seen appearing at the horizon. The astronomical sunset
is defined as the moment the upper limb of the solar disk disappears
below the horizon.

The function [swe_rise_trans()]{.fn} by default follows this definition of
astronomical sunrises and sunsets. Also, astronomical almanacs and
newspapers publish astronomical sunrises and sunset according to this
definition.

Hindu astrology and Hindu calendars use a different definition of
sunrise and sunset. They consider the Sun as rising or setting, when the
center of the solar disk is exactly at the horizon. In addition, the
Hindu method ignores atmospheric refraction. Moreover, the geocentric
rather than topocentric position is used and the small ecliptic latitude
of the Sun is ignored.

In order to calculate correct Hindu rising and setting times, the flags
`SE_BIT_NO_REFRACTION` and `SE_BIT_DISC_CENTER` must be added (or\'ed) to
the parameter `rsmi`. From Swiss Ephemeris version 2.06 on, a flag
`SE_BIT_HINDU_RISING` is supported. It includes the flags
`SE_BIT_NO_REFRACTION`, `SE_BIT_DISC_CENTER` and `SE_BIT_GEOCTR_NO_ECL_LAT`.

In order to calculate the sunrise of a given date and geographic
location, one can proceed as in the following program (tested code!):

```
int main()
{
char serr[AS_MAXCH];
double epheflag = SEFLG_SWIEPH;
int gregflag = SE_GREG_CAL;
int year = 2017;
int month = 4;
int day = 12;
int geo_longitude = 76.5; // positive for east, negative for west of Greenwich
int geo_latitude = 30.0;
int geo_altitude = 0.0;
double hour;
// array for atmospheric conditions
double datm[2];
datm[0] = 1013.25; // atmospheric pressure;
// irrelevant with Hindu method, can be set to 0
datm[1] = 15; // atmospheric temperature;
// irrelevant with Hindu method, can be set to 0
// array for geographic position
double geopos[3];
geopos[0] = geo_longitude;
geopos[1] = geo_latitude;
geopos[2] = geo_altitude; // height above sea level in meters;
// irrelevant with Hindu method, can be set to 0
swe_set_topo(geopos[0], geopos[1], geopos[2]);
int ipl = SE_SUN; // object whose rising is wanted
char starname[255]; // name of star, if a star's rising is wanted
// is "" or NULL, if Sun, Moon, or planet is calculated
double trise; // for rising time
double tset; // for setting time
// calculate the Julian day number of the date at 0:00 UT:
double tjd = swe_julday(year,month,day,0,gregflag);
// convert geographic longitude to time (day fraction) and subtract it from tjd
// this method should be good for all geographic latitudes except near in
// polar regions
double dt = geo_longitude / 360.0;
tjd = tjd - dt;
// calculation flag for Hindu risings/settings
int rsmi = SE_CALC_RISE | SE_BIT_HINDU_RISING;
// or SE_CALC_RISE + SE_BIT_HINDU_RISING;
// or SE_CALC_RISE | SE_BIT_DISC_CENTER | SE_BIT_NO_REFRACTION | SE_BIT_GEOCTR_NO_ECL_LAT;
int return_code = swe_rise_trans(tjd, ipl, starname, epheflag, rsmi, geopos, datm[0], datm[1], &trise, serr);
if (return_code == ERR) {
// error action
printf("%s\n", serr);
}
// conversion to local civil time zone must be made by the user. The Swiss Ephemeris
// does not have a function for that.
// After that, the Julian day number of the rising time can be converted into
// date and time:
swe_revjul(trise, gregflag, &year, &month, &day, &hour);
printf("sunrise: date=%d/%d/%d, hour=%.6f UT\n", year, month, day, hour);
// To calculate the time of the sunset, you can either use the same
// tjd increased or trise as start date for the search.
rsmi = SE_CALC_SET | SE_BIT_DISC_CENTER | SE_BIT_NO_REFRACTION;
return_code = swe_rise_trans(tjd, ipl, starname, epheflag, rsmi, geopos, datm[0], datm[1], &tset, serr);
if (return_code == ERR) {
// error action
printf("%s\n", serr);
}
printf("sunset : date=%d/%d/%d, hour=%.6f UT\n", year, month, day, hour);
}
```

## 8.13 swe_pheno_ut() and swe_pheno(), planetary phenomena

These functions compute phase, phase angle, elongation, apparent
diameter, apparent magnitude for the Sun, the Moon, all planets and
asteroids. The two functions do exactly the same but expect a different
time parameter.

[]{#Hlk477328995}

```
int32 swe_pheno_ut(
  double tjd_ut, /* time Jul. Day UT */
  int32 ipl, /* planet number */
  int32 iflag, /* ephemeris flag */
  double *attr, /* return array, 20 doubles, see below */
  char *serr); /* return error string */
```

[]{#Hlk477329016}

```
int32 swe_pheno(
  double tjd_et, /* time Jul. Day TT (ET) */
  int32 ipl, /* planet number */
  int32 iflag, /* ephemeris flag */
  double *attr, /* return array, 20 doubles, see below */
  char *serr); /* return error string */
```

The function returns:

```
/*
attr[0] = phase angle (Earth-planet-sun)
attr[1] = phase (illumined fraction of disc)
attr[2] = elongation of planet
attr[3] = apparent diameter of disc
attr[4] = apparent magnitude
```

**declare as `attr[20]` at least!**

```
NOTE: the lunar magnitude is quite a complicated thing,
whereas our algorithm is very simple.
The phase of the moon, its distance from the Earth and
the sun is considered, but no other factors.
iflag also allows SEFLG_TRUEPOS, SEFLG_HELCTR
*/
```

## 8.14 swe_azalt(), horizontal coordinates, azimuth, altitude

[swe_azalt()]{.fn} computes the horizontal coordinates (azimuth and
altitude) of a planet or a star from either ecliptical or equatorial
coordinates.

[]{#Hlk477329169}

```
void swe_azalt(
  double tjd_ut, // UT
  int32 calc_flag, // SE_ECL2HOR or SE_EQU2HOR
  double *geopos, // array of 3 doubles: geograph. long., lat., height
  double atpress, // atmospheric pressure in mbar (hPa)
  double attemp, // atmospheric temperature in degrees Celsius
  double *xin, // array of 3 doubles: position of body in either ecliptical or equatorial coordinates, depending on calc_flag
  double *xaz); // return array of 3 doubles, containing azimuth, true altitude, apparent altitude
```

If [calc_flag]{.fn} = `SE_ECL2HOR`, set `xin[0]` = ecl. long., `xin[1]` =
ecl. lat., (`xin[2]` = distance (not required));

else

if [calc_flag]{.fn} = `SE_EQU2HOR`, set `xin[0]` = right ascension, `xin[1]`
= declination, (`xin[2]` = distance (not required));

```
#define SE_ECL2HOR 0
#define SE_EQU2HOR 1
```

The return values are:

-   `xaz[0]` = azimuth, i.e. position degree, measured from the south
    point to west;

-   `xaz[1]` = true altitude above horizon in degrees;
-   `xaz[2]` = apparent (refracted) altitude above horizon in degrees.

The apparent altitude of a body depends on the atmospheric pressure and
temperature. If only the true altitude is required, these parameters can
be neglected.

If `atpress` is given the value 0, the function estimates the pressure
from the geographical altitude given in `geopos[2]` and `attemp`. If
`geopos[2]` (altitude) is 0, `atpress` will be estimated for sea level.

The refraction for `xaz[2]` uses the temperature lapse rate dT/dh =
0.0065 K/m. [swe_set_lapse_rate()]{.fn} changes it for the calling
thread; it is used only by [swe_azalt()]{.fn}
([swe_refrac_extended()]{.fn} takes the lapse rate as a parameter):

```
void swe_set_lapse_rate(double lapse_rate); // dT/dh in K/m, default 0.0065
```

## 8.15 swe_azalt_rev()

The function [swe_azalt_rev()]{.fn} is not precisely the reverse of
[swe_azalt()]{.fn}. It computes either ecliptical or equatorial coordinates
from azimuth and true altitude. If only an apparent altitude is given,
the true altitude has to be computed first with the function
[swe_refrac()]{.fn} (see below).

The function is defined as follows:

[]{#Hlk477329516}

```
void swe_azalt_rev(
  double tjd_ut,
  int32 calc_flag, /* either SE_HOR2ECL or SE_HOR2EQU */
  double *geopos, /* array of 3 doubles for geograph. pos. of observer */
  double *xin, /* array of 2 doubles for azimuth and true altitude of planet */
  double *xout); // return array of 2 doubles for either ecliptic or
  // equatorial coordinates, depending on calc_flag
```

For the definition of the azimuth and true altitude, see chapter 8.14 on
[swe_azalt()]{.fn}.

```
#define SE_HOR2ECL 0
#define SE_HOR2EQU 1
```

## 8.16 swe_refrac(), swe_refrac_extended(), refraction

The refraction function [swe_refrac()]{.fn} calculates either the true
altitude from the apparent altitude or the apparent altitude from the
apparent altitude. Its definition is:

[]{#Hlk477329626}

```
double swe_refrac(
  double inalt,
  double atpress, /* atmospheric pressure in mbar (hPa) */
  double attemp, /* atmospheric temperature in degrees Celsius */
  int32 calc_flag); /* either SE_TRUE_TO_APP or SE_APP_TO_TRUE */
```

where:

```
#define SE_TRUE_TO_APP 0
#define SE_APP_TO_TRUE 1
```

The refraction depends on the atmospheric pressure and temperature at
the location of the observer.

There is also a more sophisticated function [swe_refrac_extended()]{.fn}.
It allows correct calculation of refraction for altitudes above sea \>
0, where the ideal horizon and planets that are visible may have a
negative height. (for [swe_refrac()]{.fn}, negative apparent heights do not
exist!)

```
double swe_refrac_extended(
  double inalt, /* altitude of object above geometric horizon in degrees, where geometric horizon = plane perpendicular to gravity */
  double geoalt, /* altitude of observer above sea level in meters */
  double atpress, /* atmospheric pressure in mbar (hPa) */
  double attemp, /* atmospheric temperature in degrees Celsius */
  double lapse_rate, /* (dattemp/dgeoalt) = [°K/m] */
  int32 calc_flag,
  double *dret); /* array of 4 doubles; declare 20 ! */
  * - dret[0] true altitude, if possible; otherwise input value
  * - dret[1] apparent altitude, if possible; otherwise input value
  * - dret[2] refraction
  * - dret[3] dip of the horizon
  /* either SE_TRUE_TO_APP or SE_APP_TO_TRUE */
```

Function returns:

-   **case 1**, conversion from true altitude to apparent altitude:

    -   apparent altitude, if body appears above is observable above
        > ideal horizon;

    -   true altitude (the input value); otherwise

        \"Ideal horizon\" is the horizon as seen above an ideal sphere
        (e.g. as seen from an airplane over the ocean with a clear sky).

-   **case 2**, conversion from apparent altitude to true altitude:

    -   the true altitude resulting from the input apparent altitude, if
        > this value is a plausible apparent altitude, i.e. if it is a
        > position above the ideal horizon;

    -   the input altitude;

        If possible, the array `dret[]` returns the following values:

        -   `dret[0]` true altitude, if possible; otherwise input value;

        -   `dret[1]` apparent altitude, if possible; otherwise input
            > value;

        -   `dret[2]` refraction;

        -   `dret[3]` dip of the horizon.

The body is above the horizon if the `dret[0]` != `dret`\[1\].

## 8.17 Heliacal risings etc.: swe_heliacal_ut()

The function [swe_heliacal_ut()]{.fn} calculates the Julian day of the next
heliacal phenomenon after a given start date. It works between
geographic latitudes 60s -- 60n. Beyond the latitude 90 - obliquity - 0.6
deg (65.96 N or S in 2026) it returns ERR, because there the Sun does not
rise or set on some days of the year, and heliacal events need a sunrise
or sunset (since 3.00.01).

```
int32 swe_heliacal_ut(
  double tjdstart, /* Julian day number of start date for the search of the heliacal event */
  double *dgeo /* geographic position (details below) */
  double *datm, /* atmospheric conditions (details below) */
  double *dobs, /* observer description (details below) */
  char *objectname, /* name string of fixed star or planet */
  int32 event_type, /* event type (details below) */
  int32 helflag, /* calculation flag, bitmap (details below) */
  double *dret, /* result: array of at least 50 doubles, of which 3 are used at the moment */
  char * serr); /* error string */
The function returns OK or ERR.
```

Details for `dgeo[]` (array of doubles):

-   `dgeo[0]`: geographic longitude;
-   `dgeo[1]`: geographic latitude;
-   `dgeo[2]`: geographic altitude (eye height) in meters.

Details for `datm[]` (array of doubles):

-   `datm[0]`: atmospheric pressure in mbar (hPa) ;
-   `datm[1]`: atmospheric temperature in degrees Celsius;
-   `datm[2]`: relative humidity in %;
-   `datm[3]`:
    -   if `datm[3]`\>=1, then it is Meteorological Range \[km\] ;
    -   if 1>`datm[3]`\>0, then it is the total atmospheric coefficient (ktot) ;
    -   `datm[3]`=0, then the other atmospheric parameters determine the total atmospheric coefficient (ktot)

Default values:

If this is too much for you, set all these values to 0. The software
will then set the following defaults:

Pressure 1013.25, temperature 15, relative humidity 40. The values will
be modified depending on the altitude of the observer above sea level.
The defaults are used internally; the arrays `datm[]` and `dobs[]` of
the caller are not changed (until 3.01 the defaults were written into
them).

If the extinction coefficient (meteorological range) `datm[3]` is 0, the
software will calculate its value from `datm`\[0..2\].

Details for `dobs[]` (array of six doubles):

-   `dobs[0]`: age of observer in years (default = 36)
-   `dobs[1]`: Snellen ratio of observers eyes (default = 1 = normal)

The following parameters are only relevant if the flag
`SE_HELFLAG_OPTICAL_PARAMS` is set:

-   `dobs[2]`: 0 = monocular, 1 = binocular (actually a boolean)
-   `dobs[3]`: telescope magnification: 0 = default to naked eye (binocular), 1 = naked eye
-   `dobs[4]`: optical aperture (telescope diameter) in mm
-   `dobs[5]`: optical transmission

Details for `event_type`:

-   `event_type` = `SE_HELIACAL_RISING` (1): morning first (exists for all visible planets and stars);
-   `event_type` = `SE_HELIACAL_SETTING` (2): evening last (exists for all visible planets and stars);
-   `event_type` = `SE_EVENING_FIRST` (3): evening first (exists for Mercury, Venus, and the Moon);
-   `event_type` = `SE_MORNING_LAST` (4): morning last (exists for Mercury, Venus, and the Moon).

Details for `helflag`:

> `helflag` contains ephemeris flag, like `iflag` in [swe_calc()]{.fn} etc. In
> addition it can contain the following bits:

> `SE_HELFLAG_OPTICAL_PARAMS` (512): Use this with calculations for
> optical instruments.

> Unless this bit is set, the values of `dobs[2-5]` are ignored.

> `SE_HELFLAG_NO_DETAILS` (1024): provide the date, but not details like
> visibility start, optimum, and end. This bit makes the program a bit
> faster.

> `SE_HELFLAG_VISLIM_DARK` (4096): function behaves as if the Sun were at
> the nadir.

> `SE_HELFLAG_VISLIM_NOMOON` (8192): function behaves as if the Moon were
> at the nadir, i. e. the Moon as a factor disturbing the observation is
> excluded. This flag is useful if one is not really interested in the
> heliacal date of that particular year, but in general in the heliacal
> date of that epoch.

Some other `SE_HELFLAG`\_ bits found in [swephexp.h]{.file} were made for mere test
purposes and may change in future releases. Please **do not use them**
and do not request any support or information related to them.

Details for return array `dret[]` (array of doubles):

-   `dret[0]`: start visibility (Julian day number);
-   `dret[1]`: optimum visibility (Julian day number), zero if `helflag` \>= `SE_HELFLAG_AV`;
-   `dret[2]`: end of visibility (Julian day number), zero if `helflag` \>= `SE_HELFLAG_AV`.

Strange phenomena:

-   Venus' heliacal rising can occur before her heliacal setting. In
    such cases the planet may be seen both as a morning star and an
    evening star for a couple of days. Example:

swetest -hev1 -p3 -b1.1.2008 -geopos8,47,900 -at1000,10,20,0.15 -obs21,1
-n1 -lmt

Venus heliacal rising : 2009/03/23 05:30:12.4 LMT (2454913.729310),
visible for: 4.9 min

swetest -hev2 -p3 -b1.1.2008 -geopos8,47,900 -at1000,10,20,0.15 -obs21,1
-n1 -lmt

Venus heliacal setting: 2009/03/25 18:37:41.6 LMT (2454916.276175),
visible for: 15.1 min

-   With good visibility and good eye sight (high Snellen ratio), the
    "evening first" of the Moon may actually begin in the morning,
    because the Moon becomes visible before sunset. Note the LMT and
    duration of visibility in the following example:

swetest -hev3 -p1 -b1.4.2008 -geopos8,47,900 -at1000,10,40,0.15
-obs21,1.5 -n1 -lmt

Moon evening first : 2008/04/06 10:33:44.3 LMT (2454562.940096), visible
for: 530.6 min

-   Stars that are circumpolar, but come close to the horizon, may have
    an evening last and a morning first, but [swe_heliacal_ut()]{.fn} will
    not find it. It only works if a star crosses the horizon.

-   In high geographic latitudes > 55 (?), unusual things may happen.
    E.g. Mars can have a morning last appearance. In case the period of
    visibility lasts for less than 5 days, the function
    [swe_heliacal_ut()]{.fn} may miss the morning first.

-   With high geographic latitudes heliacal appearances of Mercury and
    Venus become rarer.

The user must be aware that strange phenomena occur especially for high
geographic latitudes and circumpolar objects and that the function
[swe_heliacal_ut()]{.fn} may not always be able to handle them correctly.
Special cases can best be researched using the function
[swe_vis_limit_mag()]{.fn}.

## 8.18 Magnitude limit for visibility: swe_vis_limit_mag()

The function [swe_vis_limit_mag()]{.fn} determines the limiting visual
magnitude in dark skies. If the visual magnitude mag of an object is
known for a given date (e. g. from a call of function
[swe_pheno_ut()]{.fn}), and if mag is smaller than the value returned by
[swe_vis_limit_mag()]{.fn}, then it is visible.

```
double swe_vis_limit_mag(
  double tjdut, /* Julian day number */
  double *dgeo /* geographic position (details under swe_heliacal_ut() */
  double *datm, /* atmospheric conditions (details under swe_heliacal_ut()) */
  double *dobs, /* observer description (details under swe_heliacal_ut()) */
  char *objectname, /* name string of fixed star or planet */
  int32 helflag, /* calculation flag, bitmap (details under swe_heliacal_ut()) */
  double *dret, /* result: magnitude required of the object to be visible */
  char * serr); /* error string */
```

The function returns:

-   -1 on error;

-   -2 object is below horizon;

-   0 OK, photopic vision;

-   & 1 OK, scotopic vision;

-   & 2 OK, near limit photopic/scotopic vision.

Details for arrays `dgeo[]`, `datm[]`, `dobs[]` and the other parameters
are given under "8.17. Heliacal risings etc.: [swe_heliacal_ut()]{.fn}".

Details for return array `dret[]` (array of doubles):

-   `dret[0]`: limiting visual magnitude (if `dret[0]` \> magnitude of object, then the object is visible);
-   `dret[1]`: altitude of object;
-   `dret[2]`: azimuth of object;
-   `dret[3]`: altitude of sun;
-   `dret[4]`: azimuth of sun;
-   `dret[5]`: altitude of moon;
-   `dret[6]`: azimuth of moon;
-   `dret[7]`: magnitude of object.

## 8.19 Heliacal details: swe_heliacal_pheno_ut()

The function [swe_heliacal_pheno_ut()]{.fn} provides data that are relevant
for the calculation of heliacal risings and settings. This function does
not provide data of heliacal risings and settings, just some additional
data mostly used for test purposes. To calculate heliacal risings and
settings, please use the function [swe_heliacal_ut()]{.fn} documented
further above.

```
double swe_heliacal_pheno_ut(
  double tjd_ut, /* Julian day number of hel. event as calculated by swe_heliacal_ut() */
  double *dgeo, /* geographic position (details under swe_heliacal_ut() */
  double *datm, /* atmospheric conditions (details under swe_heliacal_ut()) */
  double *dobs, /* observer description (details under swe_heliacal_ut()) */
  char *objectname, /* name string of fixed star or planet */
  int32 event_type, /* event type (details under function swe_heliacal_ut()) */
  int32 helflag, /* calculation flag, bitmap (details under swe_heliacal_ut()) */
  double *darr, /* return array, declare array of 50 doubles */
  char *serr); /* error string */
```

The return array has the following data:

```
'0=AltO [deg] topocentric altitude of object (unrefracted)
'1=AppAltO [deg] apparent altitude of object (refracted)
'2=GeoAltO [deg] geocentric altitude of object
'3=AziO [deg] azimuth of object
'4=AltS [deg] topocentric altitude of Sun
'5=AziS [deg] azimuth of Sun
'6=TAVact [deg] actual topocentric arcus visionis
'7=ARCVact [deg] actual (geocentric) arcus visionis
'8=DAZact [deg] actual difference between object's and sun's azimuth
'9=ARCLact [deg] actual longitude difference between object and sun
'10=kact [-] extinction coefficient
'11=minTAV [deg] smallest topocentric arcus visionis
'12=TfistVR [JDN] first time object is visible, according to VR
'13=TbVR [JDN optimum time the object is visible, according to VR
'14=TlastVR [JDN] last time object is visible, according to VR
'15=TbYallop [JDN] best time the object is visible, according to Yallop
'16=WMoon [deg] crescent width of Moon
'17=qYal [-] q-test value of Yallop
'18=qCrit [-] q-test criterion of Yallop
'19=ParO [deg] parallax of object
'20 Magn [-] magnitude of object
'21=RiseO [JDN] rise/set time of object
'22=RiseS [JDN] rise/set time of Sun
'23=Lag [JDN] rise/set time of object minus rise/set time of Sun
'24=TvisVR [JDN] visibility duration
'25=LMoon [deg] crescent length of Moon
'26=CVAact [deg]
'27=Illum [%] new
'28=CVAact [deg] new
'29=MSk [-]
```

# 9 Date and time conversion functions

## 9.1 Calendar date and Julian day: swe_julday(), swe_date_conversion(), /swe_revjul()

These functions are needed to convert calendar dates to the astronomical
time scale which measures time in Julian days. The []{#Hlk477330118
.anchor}Julian day number has nothing to do with Julius Cesar, who
introduced the Julian calendar, but was invented by the monk Julianus.
The Julian day number tells for a given date the number of days that
have passed since the creation of the world which was then considered to
have happened on 1 Jan - 4712 at noon. E.g. the 1.1.1900 corresponds to
the Julian day number 2415020.5.

Midnight has always a JD with fraction 0.5 because traditionally the
astronomical day started at noon. This was practical because then there
was no change of date during a night at the telescope. This also
explains why noon ephemerides were used before midnight ephemerides were
introduced early in the 20th century.

To calculate a planetary position from a date, you first convert the
date into a Julian daynumber:

```
double tjd_ut = swe_julday(jyear, jmon, jday, jut, SE_GREG_CAL);
```

Then calculate the planetary position using that Julian daynumber:

```
iflgret = swe_calc_ut(tjd_ut, SE_VENUS, iflag, x, serr);
```

The functions for date conversion to and from a Julian daynumber are
defined as follows:

[]{#Hlk477329697}

```
double swe_julday(
  int year,
  int month,
  int day,
  double hour,
  int gregflag);
```

[]{#Hlk477331070}

```
int swe_date_conversion(
  int y, int m, int d, /* year, month, day */
  double hour, /* hours (decimal, with fraction) */
  char c, /* calendar 'g'[regorian]|'j'[ulian] */
  double *tjd); /* return value for Julian day */
```

[]{#Hlk477839146}

```
void swe_revjul(
  double tjd, /* Julian day number */
  int gregflag, /* Gregorian calendar: 1, Julian calendar: 0 */
  int *year, /* target addresses for year, etc. */
  int *month, int *day, double *hour);
```

[swe_julday()]{.fn} and [swe_date_conversion()]{.fn} compute a Julian day
number from year, month, day, and hour. [swe_date_conversion()]{.fn} checks
in addition whether the date is legal. It returns `OK` or `ERR`.

[swe_revjul()]{.fn} is the reverse function of [swe_julday()]{.fn}. It
computes year, month, day and hour from a Julian day number.

With [swe_julday()]{.fn} and [swe_date_conversion()]{.fn}, variable
[]{#Hlk477329877 .anchor}`gregflag` tells the function whether the input
date is Julian calendar (`gregflag` = `SE_JUL_CAL`) or Gregorian calendar
(`gregflag` = `SE_GREG_CAL`).

With [swe_revjul()]{.fn}, `gregflag` tells the function whether the output
date should be given in the Julian or the Gregorian calendar.

Usually, you will set `gregflag` = `SE_GREG_CAL`.

## 9.2 UTC and Julian day: swe_utc_time_zone(), swe_utc_to_jd(), swe_jdet_to_utc(), swe_jdut1_to_utc()

Clock time is UTC plus the time zone offset. Planets and fixed stars
need Terrestrial Time (TT); houses and sidereal time need UT1, the time
of the Earth's rotation. [swe_julday()]{.fn} does not convert between
time scales: with a UTC date and time as input, it returns a Julian day
number in UTC, which is neither TT nor UT1. [swe_utc_to_jd()]{.fn}
returns both:

```
TT  = UTC + 32.184 s + (TAI - UTC)   (from 1972; since 1 January 2017: TT = UTC + 69.184 s)
UT1 = TT - Delta T
```

The difference DUT1 = UT1 - UTC = 69.184 s - Delta T was kept below
0.9 s by leap seconds; the last one was inserted on 31 December 2016. In
2026, the *General Conference on Weights and Measures* (*CGPM*) decided
that there will be no more leap seconds. DUT1 now changes with Delta T,
and nobody knows how fast: Delta T has even decreased slightly in recent
years. With the Delta T values of the Swiss Ephemeris, DUT1 exceeds 1 s
in absolute value from about 2031 and is about -6 s in 2050.

An application that takes [swe_julday()]{.fn} of the clock time as
`tjd_ut` computes the whole chart for the moment when UT1 equals the
clock reading, i.e. off by DUT1. Example: for 15 June 2050, 12:30 UTC,
in Zurich (DUT1 = -6.1 s), the Moon is off by 3.5 arcsec, the Ascendant
by 68 arcsec and the MC by 85 arcsec. Therefore:

-   Convert the clock time to UTC with [swe_utc_time_zone()]{.fn} and
    then with [swe_utc_to_jd()]{.fn} to `dret[0]` (TT) and `dret[1]`
    (UT1). Use `dret[1]` as `tjd_ut` for all functions with "\_ut" in
    their names and for the house functions. [swe_calc_ut()]{.fn} with
    `dret[1]` gives the same result as [swe_calc()]{.fn} with `dret[0]`.

-   Before 1972, [swe_utc_to_jd()]{.fn} treats its input time as UT1;
    `dret[1]` then equals the result of [swe_julday()]{.fn}. (UTC was
    introduced in 1961; until 1971 the length of the UTC second was
    changed so that UTC remained very close to UT1.)

-   A time returned by a function with "\_ut" (rising, eclipse, ...) is
    UT1: convert it to UTC with [swe_jdut1_to_utc()]{.fn}, not with
    [swe_revjul()]{.fn}. For a time in TT, use [swe_jdet_to_utc()]{.fn}.

-   Store the clock time and the time zone as entered, not `tjd_ut`: UT1
    depends on Delta T, which changes with each update of the Delta T
    table (section 10.5).

These functions exist since Swiss Ephemeris version 1.76. The past leap
seconds are built into the Swiss Ephemeris.

Note that the Swiss Ephemeris does not have any information about time
zones. You have to find out the time zone offset you need from other
sources, e.g. from the *tz database*
(<https://en.wikipedia.org/wiki/Tz_database>, retrieved 26 oct 2026).

**NOTE**: At a past leap second, the input or output time may be
60.9999 seconds. Input or output forms in your application have to allow
for this.

```
/* swe_utc_time_zone():
* transform local civil time to UTC or UTC to local civil time
*
* input:
* iyear ... dsec date and time
* d_timezone timezone offset of location (to be found in tz database)
* output:
* iyear_out ... dsec_out
*
* For time zones east of Greenwich, d_timezone is positive.
* For time zones west of Greenwich, d_timezone is negative.
*
* For conversion from local civil time to utc, use +d_timezone.
* For conversion from utc to local civil time, use -d_timezone.
*/
void swe_utc_time_zone(
  /* input date */
  int32 iyear, int32 imonth, int32 iday,
  int32 ihour, int32 imin, double dsec,
  double d_timezone, /* timezone offset of location (to be found in tz database) */
  /* output date */
  int32 *iyear_out, int32 *imonth_out, int32 *iday_out,
  int32 *ihour_out, int32 *imin_out, double *dsec_out);
/* swe_utc_to_jd():
* input: date and time (UTC), calendar flag.
* output: an array of doubles with Julian Day number in TT (ET) and UT (UT1)
* an error message (on error)
* The function returns OK or ERR.
*/
int32 swe_utc_to_jd(
  int32 iyear, int32 imonth, int32 iday,
  int32 ihour, int32 imin, double dsec, /* NOTE: second is a decimal */
  int32 gregflag, /* Gregorian calendar: 1, Julian calendar: 0 */
  double *dret, /* return array, two doubles:
  * dret[0] = Julian day in TT (ET)
  * dret[1] = Julian day in UT (UT1) */
  char *serr); /* error string */
/* swe_jdet_to_utc():
* input: Julian day number in TT (ET), calendar flag
* output: year, month, day, hour, min, sec in UTC */
void swe_jdet_to_utc(
  double tjd_et, /* Julian day number in TT (ET) */
  int32 gregflag, /* Gregorian calendar: 1, Julian calendar: 0 */
  int32 *iyear, int32 *imonth, int32 *iday,
  int32 *ihour, int32 *imin, double *dsec); /* NOTE: second is a decimal */
/* swe_jdut1_to_utc():
* input: Julian day number in UT (UT1), calendar flag
* output: year, month, day, hour, min, sec in UTC */
void swe_jdut1_to_utc(
  double tjd_ut, /* Julian day number in UT (UT1) */
  int32 gregflag, /* Gregorian calendar: 1, Julian calendar: 0 */
  int32 *iyear, int32 *imonth, int32 *iday,
  int32 *ihour, int32 *imin, double *dsec); /* NOTE: second is a decimal */
```

*From a clock date and time to planets and houses, and a time back to clock time (tested with SE 3.00.00):*

```
#include <stdio.h>
#include "swephexp.h"
int main(void)
{
  /* clock time as entered: 15 June 2050, 14:30 summer time in Zurich (UTC + 2 h) */
  int32 iyear = 2050, imonth = 6, iday = 15, ihour = 14, imin = 30;
  double dsec = 0;
  double d_timezone = 2.0; /* east of Greenwich is positive */
  int32 gregflag = SE_GREG_CAL;
  double geolat = 47.37, geolon = 8.55;
  int32 iy, im, id, ih, imn;
  double ds, dret[2], tjd_ut, xx[6], cusps[13], ascmc[10];
  char serr[AS_MAXCH];
  /* local civil time to UTC */
  swe_utc_time_zone(iyear, imonth, iday, ihour, imin, dsec, d_timezone,
    &iy, &im, &id, &ih, &imn, &ds);
  /* UTC to Julian day numbers in TT and UT1 */
  if (swe_utc_to_jd(iy, im, id, ih, imn, ds, gregflag, dret, serr) == ERR) {
    fprintf(stderr, "%s\n", serr);
    return 1;
  }
  tjd_ut = dret[1]; /* UT1; dret[0] is TT */
  /* planets: swe_calc_ut() with tjd_ut, or swe_calc() with dret[0] (same result) */
  if (swe_calc_ut(tjd_ut, SE_MOON, SEFLG_SPEED, xx, serr) == ERR) {
    fprintf(stderr, "%s\n", serr);
    return 1;
  }
  /* houses always with tjd_ut */
  swe_houses(tjd_ut, geolat, geolon, 'P', cusps, ascmc);
  printf("Moon %.6f  Asc %.6f  MC %.6f\n", xx[0], ascmc[SE_ASC], ascmc[SE_MC]);
  /* a time in UT1 (e.g. from swe_rise_trans()) back to local civil time */
  swe_jdut1_to_utc(tjd_ut, gregflag, &iy, &im, &id, &ih, &imn, &ds);
  swe_utc_time_zone(iy, im, id, ih, imn, ds, -d_timezone,
    &iy, &im, &id, &ih, &imn, &ds);
  printf("%d-%02d-%02d %02d:%02d:%06.3f\n", iy, im, id, ih, imn, ds);
  return 0;
}
```

## 9.3 Handling of future leap seconds and the file seleapsec.txt

This chapter and the file [seleapsec.txt]{.file} are obsolete. In 2026, the
*General Conference on Weights and Measures* (abbreviated *CGPM*)
decided that there won't be any more leap seconds in the future. Only in
the very far future, maybe in 1000 years, when the difference between
UT1 and UTC will amount to an hour, a leap hour will be inserted.

## 9.4 Mean solar time versus True solar time: swe_time_equ(), swe_lmt_to_lat(), swe_lat_to_lmt()

[]{#Hlk477330492 .anchor}Universal Time (UT or UTC) is based on Mean
Solar Time, AKA Local Mean Time, which is a uniform measure of time. A
day has always the same length, independent of the time of the year.

In the centuries before mechanical clocks where used, when the reckoning
of time was mostly based on sun dials, the True Solar Time was used,
also called Local Apparent Time.

The difference between Local Mean Time and Local Apparent Time is called
the []{#Hlk477840429 .anchor}*equation of time*. This difference can
become as large as 20 minutes.

If a historical date was noted in Local Apparent Time, it must first be
converted to Local Mean Time by applying the equation of time, before it
can be used to compute Universal Time (for the houses) and finally
[Ephemeris Time](#Hlk477830987) (for the planets).

This conversion can be done using the function [swe_lat_to_lmt()]{.fn}. The
reverse function is [swe_lmt_to_lat()]{.fn}. If required, the equation of
time itself, i. e. the value `e =` LAT - LMT, can be calculated using the
function [swe_time_equ()]{.fn}:

[]{#Hlk477330339}

```
/* Equation of Time
* The function returns the difference between local apparent and local mean time in days.
* E = LAT - LMT
* Input variable tjd is UT.
*/
int swe_time_equ(
  double tjd,
  double* e,
  char* serr);
```

For conversions between Local Apparent Time and Local Mean Time, it is
recommended to use the following functions:

```
/* converts Local Mean Time (LMT) to Local Apparent Time (LAT) */
/* tjd_lmt and tjd_lat are a Julian day number
* geolon is geographic longitude, where eastern longitudes are positive,
* western ones negative */
int32 swe_lmt_to_lat(
  double tjd_lmt,
  double geolon,
  double *tjd_lat,
  char *serr);
/* converts Local Apparent Time (LAT) to Local Mean Time (LMT) */
int32 swe_lat_to_lmt(
  double tjd_lat,
  double geolon,
  double *tjd_lmt,
  char *serr);
```

## 9.5 A note on year numbering

There are two numbering systems for years before the year 1 CE. The
***historical numbering system*** (indicated with BCE) has no year zero.
Year 1 BCE is followed directly by year 1 CE.

The ***astronomical year numbering system*** does have a year zero;
years before the common era are indicated by negative year numbers. The
sequence is year -1, year 0, year 1 CE.

The historical year 1 BCE corresponds to astronomical year 0,

the historical year 2 BCE corresponds to astronomical year -1, etc.

Our date and time conversion functions **use the astronomical year
numbering** both in input and output.

# 10 Delta T-related functions

Sidereal time and the astrological houses are computed with a Julian day
number in Universal Time (UT1; from a clock time, get it with
[swe_utc_to_jd()]{.fn}, see 9.2). However, planetary or fixed star positions need to
be calculated using Terrestrial Time (TT) (former Ephemeris time (ET)).
The difference between UT and TT is defined as follows:

```
tjd_tt = tjd_ut + swe_deltat_ex(tjd_ut, ephe_flag, serr);
```

On the other hand, to calculate UT from TT, you need an iteration

```
double tjd_ut = tjd_tt;
for (int i = 0; i < 3; i++) {
tjd_ut = tjd_tt - swe_deltat_ex(tjd_ut, ephe_flag, serr);
}
```

**You can avoid this complication** by using functions such as
[swe_calc_ut()]{.fn} or [swe_fixstar2_ut()]{.fn}, which have a **"\_ut"** in
their names. These functions call [swe_deltat_ex]{.fn}() themselves
internally.

However, if for any reasons you need calculations in []{#Hlk477830987
.anchor}Terrestrial Time (TT) and use functions such as [swe_calc]{.fn}()
or [swe_fixstar2]{.fn}(), you may have to convert UT into TT or TT into UT.
To do this, you will need the function [swe_deltat_ex()]{.fn} or the older
[swe_deltat()]{.fn}.

The calculation of Delta T depends on the tidal acceleration of the
Moon, which depends on the ephemeris chosen. The function
[swe_deltat_ex()]{.fn} can provide ephemeris-dependent values of Delta T.
The old function [swe_deltat()]{.fn}, on the other hand, makes an unsafe
guess of what ephemeris is being used. It is therefore safer to use the
function [swe_deltat_ex()]{.fn}.

In case you need to control the tidal acceleration of the Moon, you can
use the functions [swe_get_tid_acc()]{.fn} and [swe_set_tid_acc()]{.fn};

## 10.1 swe_deltat_ex()

Please read the explanations given above in chapter 10.

This function provides Delta T for a given Julian daynumber.

```
/* delta t from Julian day number */
double swe_deltat_ex(
  double tjd,
  int32 ephe_flag,
  char *serr);
```

where

-   `tjd_ut =` Julian day in UT
-   `ephe_flag =` ephemeris flag (one of `SEFLG_SWIEPH`, `SEFLG_JPLEPH`; with SE2
also `SEFLG_MOSEPH`)

-   `serr =` string pointer for warning messages.

If the function is called with `SEFLG_SWIEPH` before calling
[swe_set_ephe_path()]{.fn}, or with or `SEFLG_JPLEPH` before calling
[swe_set_jpl_file()]{.fn}, then it returns a warning.

## 10.2 swe_deltat()

This is SE's older Delta T function.

For correct values of Delta T, it is better to use the newer function
[swe_deltat_ex()]{.fn} (see 10.1 above).

[]{#Hlk477840778}

```
/* delta t from Julian day number */
double swe_deltat(
  double tjd);
```

where

-   `tjd =` Julian day in UT, `tjde` = in TT

This function is safe only:

-   if your software consistently uses the same ephemeris flag;

-   if your software consistently uses the same ephemeris files (with `SEFLG_SWIEPH`);

-   if you first call [swe_set_ephe_path()]{.fn} (with `SEFLG_SWIEPH`) and
    [swe_set_jpl_file()]{.fn} (with `SEFLG_JPLEPH`).

## 10.3 swe_set_tid_acc(), swe_get_tid_acc()

To find out the value of the tidal acceleration currently used, call the
function

[]{#Hlk477840792}

```
/* get tidal acceleration used in swe_deltat() */
double swe_get_tid_acc(void);
```

In order to set a tidal acceleration to be used, call the function

[]{#Hlk477840801}

```
/* set tidal acceleration to be used in swe_deltat() */
void swe_set_tid_acc(double t_acc);
```

With Swiss Ephemeris versions until 1.80, this function had **always**
to be used, if a nonstandard ephemeris like DE200 or DE421 was used.

Since Swiss Ephemeris version 2.00, this function is usually not needed,
because the value is automatically set according to the ephemeris files
selected or available. However, under certain circumstances, users may
want to control the tidal acceleration themselves.

Thus, in order to get the currently used value, call:

```
acceleration = swe_get_tid_acc();
```

In order to set a different value, call:

```
swe_set_tid_acc(acceleration);
```

The values that acceleration can have are listed in [swephexp.h]{.file}. (e.g.
`SE_TIDAL_200`, etc.)

Once the function [swe_set_tid_acc()]{.fn} has been used, the automatic
setting of tidal acceleration is blocked. In order to unblock it again,
call

```
swe_set_tid_acc(SE_TIDAL_AUTOMATIC);
```

## 10.4 swe_set_delta_t\_userdef()

```
/* set fixed Delta T value to be returned by swe_deltat() */
void swe_set_delta_t_userdef(
  double t_acc);
```

This function allows the user to set a fixed Delta T value that will be
returned by [swe_deltat()]{.fn} or [swe_deltat_ex()]{.fn}.

The same Delta T value will then be used by [swe_calc_ut()]{.fn}, eclipse
functions, heliacal functions, and all functions that require UT as
input time.

In order to return to automatic Delta T, call this function with the
following value:

```
swe_set_delta_t_userdef(SE_DELTAT_AUTOMATIC);
```

## 10.5 Future updates of Delta T and the file swe_deltat.txt

Delta T values for future years can only be estimated. The Swiss
Ephemeris has a built-in table with one value of Delta T per year, for
1 January: observed values up to the current year and a prediction from
IERS Bulletin A for the following year. After the end of the table, a
polynomial (Stephenson, Morrison and Hohenkerk 2016) takes over, with a
transition within 100 years. The table is updated every year in
January, after the observed value for 1 January has been published.

Users who do not update the Swiss Ephemeris can add or override values
in the file [swe_deltat.txt]{.file} (or [sedeltat.txt]{.file}) in the
ephemeris path. Each line holds a year and Delta T in seconds for
1 January of that year; lines starting with `#` are comments. The years
must follow each other without gaps. The file is read once, at the first
computation of Delta T. A program that sets the ephemeris path with
[swe_set_ephe_path()]{.fn} must do so before; otherwise the file is
searched in the default path (or in `SE_EPHE_PATH` from the environment).

```
# Delta T in seconds for 1 January of the year
2026 69.1099
2027 69.3067
```

# 11 The function swe_set_topo() for topocentric planet positions

[]{#Hlk477841944}

```
void swe_set_topo( /* 3 doubles for geogr. longitude, latitude, height above sea.
double geolon, * eastern longitude is positive,
double geolat, * western longitude is negative,
double altitude); * northern latitude is positive,
* southern latitude is negative */
```

This function must be called before topocentric planet positions for a
certain birth place can be computed. It tells the Swiss Ephemeris what
geographic position is to be used. Geographic longitude `geolon` and
latitude `geolat` must be in degrees, the altitude above sea must be in
meters. Longitude and latitude refer to the WGS84 ellipsoid (a = 6378137 m,
1/f = 298.257223563), as GPS coordinates do. Polar motion is not applied:
the observer's place can be off by some meters (1 January 2025: 3 m in
latitude, 7 m in longitude at 47 N), the topocentric Moon by a few mas
(compared with JPL Horizons up to 4.2 mas; with polar motion 0.7 mas).
Neglecting the altitude can result in an error of about 2 arc
seconds with the Moon at an altitude 3000 m. After calling
[swe_set_topo()]{.fn}, add `SEFLG_TOPOCTR` to `iflag` and call [swe_calc()]{.fn}
in the same way as with an ordinary computation. E.g.:

```
swe_set_topo(geo_lon, geo_lat, altitude_above_sea);
iflag |= SEFLG_TOPOCTR;
for (i = 0; i < NPLANETS; i++) {
iflgret = swe_calc(tjd, ipl, iflag, xp, serr);
printf("%f\n", xp[0]);
}
```

[swe_close()]{.fn} deletes the geographic position: after it, call
[swe_set_topo()]{.fn} again before topocentric calculations.

**Functions with a place of their own.** Since 3.01.00 no function changes
the geographic position set with [swe_set_topo()]{.fn}. The eclipse,
occultation, rise and set, Gauquelin sector and heliacal functions
compute for the place given to them and keep the position of the caller.
Until 3.00.01 they set their place with [swe_set_topo()]{.fn}, and
topocentric positions afterwards referred to it.

# 12 Sidereal mode functions

## 12.1 swe_set_sid_mode()

[]{#Hlk477842044}

```
void swe_set_sid_mode(int32 sid_mode, double t0, double ayan_t0);
```

This function can be used to specify the mode for sidereal computations.

[swe_calc_ut()]{.fn} or [swe_fixstar_ut()]{.fn} has then to be called using
the bit `SEFLG_SIDEREAL`.

If [swe_set_sid_mode()]{.fn} is not called, the default ayanamsha according
to Fagan/Bradley is used.

If a predefined mode is wanted, the variable []{#Hlk477842160
.anchor}`sid_mode` has to be set, while `t0` and []{#Hlk477842217
.anchor}`ayan_t0` are not considered, i.e. they can be 0. The predefined
[]{#Hlk477860745 .anchor}sidereal modes are:

```
#define SE_SIDM_FAGAN_BRADLEY 0
#define SE_SIDM_LAHIRI 1
#define SE_SIDM_DELUCE 2
#define SE_SIDM_RAMAN 3
#define SE_SIDM_USHASHASHI 4
#define SE_SIDM_KRISHNAMURTI 5
#define SE_SIDM_DJWHAL_KHUL 6
#define SE_SIDM_YUKTESHWAR 7
#define SE_SIDM_JN_BHASIN 8
#define SE_SIDM_BABYL_KUGLER1 9
#define SE_SIDM_BABYL_KUGLER2 10
#define SE_SIDM_BABYL_KUGLER3 11
#define SE_SIDM_BABYL_HUBER 12
#define SE_SIDM_BABYL_ETPSC 13
#define SE_SIDM_ALDEBARAN_15TAU 14
#define SE_SIDM_HIPPARCHOS 15
#define SE_SIDM_SASSANIAN 16
#define SE_SIDM_GALCENT_0SAG 17
#define SE_SIDM_J2000 18
#define SE_SIDM_J1900 19
#define SE_SIDM_B1950 20
#define SE_SIDM_SURYASIDDHANTA 21
#define SE_SIDM_SURYASIDDHANTA_MSUN 22
#define SE_SIDM_ARYABHATA 23
#define SE_SIDM_ARYABHATA_MSUN 24
#define SE_SIDM_SS_REVATI 25
#define SE_SIDM_SS_CITRA 26
#define SE_SIDM_TRUE_CITRA 27
#define SE_SIDM_TRUE_REVATI 28
#define SE_SIDM_TRUE_PUSHYA 29
#define SE_SIDM_GALCENT_RGBRAND 30
#define SE_SIDM_GALEQU_IAU1958 31
#define SE_SIDM_GALEQU_TRUE 32
#define SE_SIDM_GALEQU_MULA 33
#define SE_SIDM_GALALIGN_MARDYKS 34
#define SE_SIDM_TRUE_MULA 35
#define SE_SIDM_GALCENT_MULA_WILHELM 36
#define SE_SIDM_ARYABHATA_522 37
#define SE_SIDM_BABYL_BRITTON 38
#define SE_SIDM_TRUE_SHEORAN 39
#define SE_SIDM_GALCENT_COCHRANE 40
#define SE_SIDM_GALEQU_FIORENZA 41
#define SE_SIDM_VALENS_MOON 42
#define SE_SIDM_LAHIRI_1940 43
#define SE_SIDM_LAHIRI_VP285 44
#define SE_SIDM_KRISHNAMURTI_VP291 45
#define SE_SIDM_LAHIRI_ICRC 46
#define SE_SIDM_USER 255
```

The function [swe_get_ayanamsa_name()]{.fn} returns the name of the
ayanamsha.

```
const char *swe_get_ayanamsa_name(int32 isidmode)
```

namely:

```
"Fagan/Bradley", 0 SE_SIDM_FAGAN_BRADLEY
"Lahiri", 1 SE_SIDM_LAHIRI
"De Luce", 2 SE_SIDM_DELUCE
"Raman", 3 SE_SIDM_RAMAN
"Usha/Shashi", 4 SE_SIDM_USHASHASHI
"Krishnamurti", 5 SE_SIDM_KRISHNAMURTI
"Djwhal Khul", 6 SE_SIDM_DJWHAL_KHUL
"Yukteshwar", 7 SE_SIDM_YUKTESHWAR
"J.N. Bhasin", 8 SE_SIDM_JN_BHASIN
"Babylonian/Kugler 1", 9 SE_SIDM_BABYL_KUGLER1
"Babylonian/Kugler 2", 10 SE_SIDM_BABYL_KUGLER2
"Babylonian/Kugler 3", 11 SE_SIDM_BABYL_KUGLER3
"Babylonian/Huber", 12 SE_SIDM_BABYL_HUBER
"Babylonian/Eta Piscium", 13 SE_SIDM_BABYL_ETPSC
"Babylonian/Aldebaran = 15 Tau", 14 SE_SIDM_ALDEBARAN_15TAU
"Hipparchos", 15 SE_SIDM_HIPPARCHOS
"Sassanian", 16 SE_SIDM_SASSANIAN
"Galact. Center = 0 Sag", 17 SE_SIDM_GALCENT_0SAG
"J2000", 18 SE_SIDM_J2000
"J1900", 19 SE_SIDM_J1900
"B1950", 20 SE_SIDM_B1950
"Suryasiddhanta", 21 SE_SIDM_SURYASIDDHANTA
"Suryasiddhanta, mean Sun", 22 SE_SIDM_SURYASIDDHANTA_MSUN
"Aryabhata", 23 SE_SIDM_ARYABHATA
"Aryabhata, mean Sun", 24 SE_SIDM_ARYABHATA_MSUN
"SS Revati", 25 SE_SIDM_SS_REVATI
"SS Citra", 26 SE_SIDM_SS_CITRA
"True Citra", 27 SE_SIDM_TRUE_CITRA
"True Revati", 28 SE_SIDM_TRUE_REVATI
"True Pushya (PVRN Rao) ", 29 SE_SIDM_TRUE_PUSHYA
"Galactic Center (Gil Brand) ", 30 SE_SIDM_GALCENT_RGBRAND
"Galactic Equator (IAU1958) ", 31 SE_SIDM_GALEQU_IAU1958
"Galactic Equator", 32 SE_SIDM_GALEQU_TRUE
"Galactic Equator mid-Mula", 33 SE_SIDM_GALEQU_MULA
"Skydram (Mardyks) ", 34 SE_SIDM_GALALIGN_MARDYKS
"True Mula (Chandra Hari) ", 35 SE_SIDM_TRUE_MULA
"Dhruva/Gal.Center/Mula (Wilhelm) ", 36 SE_SIDM_GALCENT_MULA_WILHELM
"Aryabhata 522", 37 SE_SIDM_ARYABHATA_522
"Babylonian/Britton", 38 SE_SIDM_BABYL_BRITTON
"\"Vedic\"/Sheoran 39 SE_SIDM_TRUE_SHEORAN
"Cochrane (Gal.Center = 0 Cap)" 40 SE_SIDM_GALCENT_COCHRANE
"Galactic Equator (Fiorenza)", 41 SE_SIDM_GALEQU_FIORENZA
"Vettius Valens", 42 SE_SIDM_VALENS_MOON
"Lahiri 1940", 43 SE_SIDM_LAHIRI_1940
"Lahiri VP285", 44 SE_SIDM_LAHIRI_VP285
"Krishnamurti-Senthilathiban", 45 SE_SIDM_KRISHNAMURTI_VP291
"Lahiri ICRC", 46 SE_SIDM_LAHIRI_ICRC
```

For information about the sidereal modes, please read the chapter on
sidereal calculations in <https://www.astro.com/swisseph/swisseph.htm>
(retrieved 25 october 2026).

Thus, in order to calculate planetary positions using the Lahiri
ayanamsha, write:

[swe_set_sid_mode]{.fn}(`SE_SIDM`\_ LAHIRI, 0, 0);

```
iflag |= SEFLG_SIDEREAL;
for (i = 0; i < NPLANETS; i++) {
iflgret = swe_calc(tjd, ipl, iflag, xp, serr);
printf("%f\n", xp[0]);
}
```

[Defining your own ayanamsha]{.ul}

To define your own ayanamsha, use `SE_SIDM_USER` (=255) and set the
reference date **(**`t0`**)** and the initial value of the ayanamsha
(`ayan_t0`), where

```
ayan_t0 = tropical_position_t0 -- sidereal_position_t0.
```

Thus, you can do it as follows:

```
swe_set_sid_mode(SE_SIDM_USER, 1720935.589444445, 0); /* ayanamsha 0 on 1 Sept. 1 BCE */
```

Or:

```
swe_set_sid_mode(SE_SIDM_USER, 2415020.5, 22.46); /* ayanamsha 22.46 on 1 Jan. 1900 */
iflag |= SEFLG_SIDEREAL;
for (i = 0; i < NPLANETS; i++) {
iflgret = swe_calc(tjd, ipl, iflag, xp, serr);
printf("%f\n", xp[0]);
}
```

If a user-defined ayanamsha is set using `SE_SIDM_USER`, then the `t0` is
usually considered to be TT (ET). However, `t0` can be provided as UT if
`SE_SIDM_USER` is combined with `SE_SIDBIT_USER_UT`.

```
/* with user-defined ayanamsha, t0 is UT */
#define SE_SIDBIT_USER_UT 1024
```

E.g.:

```
swe_set_sid_mode(SE_SIDM_USER + SE_SIDBIT_USER_UT, 1720935.589444445, 0);
iflag |= SEFLG_SIDEREAL;
for (i = 0; i < NPLANETS; i++) {
iflgret = swe_calc(tjd, ipl, iflag, xp, serr);
printf("%f\n", xp[0]);
}
```

[Special uses of the sidereal functions]{.ul}

Without additional specifications, the traditional method for sidereal
ephemerides is used, i.e. the ayanamsha measured on the ecliptic of `t0`
is subtracted from tropical positions referred to the ecliptic of date.

**NOTE**: this method will not provide accurate results if you want
coordinates referred to the ecliptic of one of the following equinoxes:

```
#define SE_SIDM_J2000 18
#define SE_SIDM_J1900 19
#define SE_SIDM_B1950 20
```

Instead, you have to use a correct coordinate transformation as
described below:

*a) Sidereal positions relative to the ecliptic of `t0`*

To understand this and the following options, please study them in the
General Documentation of the Swiss Ephemeris
(<https://www.astro.com/swisseph/swisseph.htm>, retrieved 25 october
2026).

If a transformation to the **ecliptic of** **`t0`** is required, the
following bit can be added ('ored') to the value of the variable
`sid_mode`:

```
/* for projection onto ecliptic of t0 */
#define SE_SIDBIT_ECL_T0 256
```

E.g.:

```
swe_set_sid_mode(SE_SIDM_J2000 + SE_SIDBIT_ECL_T0, 0, 0);
iflag |= SEFLG_SIDEREAL;
for (i = 0; i < NPLANETS; i++) {
iflgret = swe_calc(tjd, ipl, iflag, xp, serr);
printf("%f\n", xp[0]);
}
```

This procedure is mandatory for the following sidereal modes, i.e. for
transformation to the ecliptic of one of the standard equinoxes:

```
#define SE_SIDM_J2000 18
#define SE_SIDM_J1900 19
#define SE_SIDM_B1950 20
```

*b) Sidereal positions relative to the ecliptic of date*

If a transformation to the **ecliptic of** **date** is required the
following bit can be added ('ored') to the value of the variable
`sid_mode`:

```
/* for projection onto ecliptic of t0 */
#define SE_SIDBIT_ECL_DATE 2048
```

E.g.:

```
swe_set_sid_mode(SE_SIDM_J2000 + SE_SIDBIT_ECL_DATE, 0, 0);
iflag |= SEFLG_SIDEREAL;
for (i = 0; i < NPLANETS; i++) {
iflgret = swe_calc(tjd, ipl, iflag, xp, serr);
printf("%f\n", xp[0]);
}
```

*c) calculating precession-corrected transits*

The function [swe_set_sid_mode()]{.fn} can also be used for calculating
"precession-corrected transits". There are two methods, of which you
have to choose the one that is more appropriate for you:

1.  If you already have tropical positions of a natal chart, you can
    proceed as follows:

```
iflgret = swe_calc(tjd_et_natal, SE_ECL_NUT, 0, x, serr);
nut_long_natal = x[2];
swe_set_sid_mode(SE_SIDBIT_USER + SE_SIDBIT_ECL_T0, tjd_et, nut_long_natal);
```

where `tjd_et_natal` is the Julian day of the natal chart (Terrestrial
Time).

After this, calculate the transits, using the function [swe_calc()]{.fn} with
the sidereal bit:

```
iflag |= SEFLG_SIDEREAL;
iflgret = swe_calc(tjd_et_transit, ipl_transit, iflag, xpt, serr);
```

2.  If you do not have tropical natal positions yet, if you do not need
    them and are just interested in transit times, you can have it
    simpler:

```
swe_set_sid_mode(SE_SIDBIT_USER + SE_SIDBIT_ECL_T0, tjd_et, 0);
iflag |= SEFLG_SIDEREAL;
iflgret = swe_calc(tjd_et_natal, ipl_natal, iflag, xp, serr);
iflgret = swe_calc(tjd_et_transit, ipl_transit, iflag, xpt, serr);
```

In this case, the natal positions will be tropical but without nutation.
Note that you should not use them for other purposes.

*d) solar system rotation plane.*

For sidereal positions referred to the solar system rotation plane, use
the flag:

```
/* for projection onto solar system rotation plane */
#define SE_SIDBIT_SSY_PLANE 512
```

**NOTE**: [swe_close()]{.fn} deletes the sidereal mode: after it, call
[swe_set_sid_mode()]{.fn} again, else sidereal positions use the default
Fagan/Bradley.

## 12.2 swe_get_ayanamsa_ex_ut(), swe_get_ayanamsa_ex(), swe_get_ayanamsa_ut() and swe_get_ayanamsa()

[]{#Hlk477856443}These functions compute the ayanamsha, i.e. the distance of the tropical
vernal point from the sidereal zero point of the zodiac:

[]{#Hlk477856452}

```
ayanamsha = pos_trop -- pos_sid
/* input variables:
* tjd_ut = Julian day number in UT
* (tjd_et = Julian day number in ET/TT)
* iflag = ephemeris flag (one of SEFLG_SWIEPH, SEFLG_JPLEPH)
* plus some other optional SEFLG_...
* output values
* daya = ayanamsha value (pointer to double)
* serr = error message or warning (pointer to string)
* The function returns either the ephemeris flag used or ERR (-1)
*/
int32 swe_get_ayanamsa_ex_ut(
  double tjd_ut,
  int32 iflag,
  double *daya,
  char *serr);
int32 swe_get_ayanamsa_ex(
  double tjd_et,
  int32 iflag,
  double *daya,
  char *serr);
double swe_get_ayanamsa_ut(
  double tjd_ut); /* input: Julian day number in UT */
double swe_get_ayanamsa(
  double tjd_et); /* input: Julian day number in ET/TT */
```

Note:

-   The functions [swe_get_ayanamsa()]{.fn} and [swe_get_ayanamsa_ut()]{.fn}
    provide the ayanamsha without nutation.

-   The functions [swe_get_ayanamsa_ex()]{.fn} and
    [swe_get_ayanamsa_ex_ut()]{.fn} provide the ayanamsha with or without
    nutation depending on the parameter `iflag`. If `iflag` contains
    (`SEFLG_NONUT`) the ayanamsha value is calculated without nutation,
    otherwise it is calculated including nutation.

It is **not** recommended to use the ayanamsha functions for calculating
sidereal planetary positions from tropical positions, since this could
lead to complicated confusions. For sidereal planets, please use
[swe_calc_ut()]{.fn} or [swe_calc()]{.fn} with the flag `SEFLG_SIDEREAL`. Use
the ayanamsha function only if you need to know its value, e.g. if you
want to indicate the value of the ayanamsha on a horoscope chart. In
this case, it is recommended to indicate the ayanamsha including
nutation. Ayanamsha without nutation may be useful in historical
research, where the focus usually is on the mere precessional component
of the ayanamsha.

With "true" ayanamshas such as "True Chitrapaksha" etc. the flags
`SEFLG_TRUEPOS`, `SEFLG_NOABERR` and `SEFLG_NOGDEFL` can be used. However,
users should not do that unless they really understand what they are
doing. It means that the same flags are internally used for the
calculation of the reference star (e.g. Citra/Spica). Slightly different
ayanamsha values will result depending on these flags.

Before calling one of these functions, you have to set the sidereal mode
with **[swe_set_sid_mode](#Hlk477842044)()**, unless you want the
default sidereal mode, which is the Fagan/Bradley ayanamsha.

The functions [swe_get_ayanamsa_ex_ut()]{.fn} and [swe_get_ayanamsa_ex()]{.fn}
were introduced with Swiss Ephemeris version 2.02, the former expecting
input time as UT, the latter as TT/ET.

These functions are **better** than the older functions
[swe_get_ayanamsa_ut()]{.fn} and [swe_get_ayanamsa()]{.fn}. The function
[swe_get_ayanamsa_ex_ut()]{.fn} uses a Delta T consistent with the
`ephe_flag` specified.

The function [swe_get_ayanamsa_ex()]{.fn} does not depend on Delta T;
however, with fixed-star-based ayanamshas like True Chitrapaksha or True
Revati, the fixed star position also depends on the solar ephemeris
(annual aberration of the star), which can be calculated with any of the
three ephemeris flags.

The differences between the values provided by the new and old functions
are **very small** and possibly only relevant for precision fanatics.

The function [swe_get_ayanamsa_ut()]{.fn} was introduced with Swisseph
Version 1.60 and expects Universal Time instead of Terrestrial Time.
(cf. [swe_calc_ut()]{.fn} and [swe_calc()]{.fn})

# 13 The Ephemeris file related functions (moved to 2.)

Information concerning the functions [swe_set_ephe_path()]{.fn},
[swe_close()]{.fn}, [swe_set_jpl_file()]{.fn}, and [swe_version()]{.fn} has been
moved to [**chapter 2**](#swe_set_ephe_path).

# 14 The sign of geographical longitudes in SE functions

There is a disagreement between American and European programmers
whether eastern or western geographical longitudes ought to be
considered positive. Americans prefer to have West longitudes positive;
Europeans prefer the older tradition that considers East longitudes as
positive and West longitudes as negative.

The Astronomical Almanac still follows the European method. It gives the
geographical coordinates of observatories in \"East longitude\".

The Swiss Ephemeris also **follows** the European style. All Swiss
Ephemeris functions that use geographical coordinates consider
**positive geographical longitudes as East** and **negative ones as
West**.

E.g. 87w39 = -87.65° (Chicago IL/USA) and 8e33 = +8.55° (Zurich,
Switzerland).

There is no such controversy about northern and southern geographical
latitudes. North is always positive and south is negative.

## 14.1 Geographic versus geocentric latitude

There is some confusion among astrologers whether they should use
geographic latitude (also called geodetic latitude) or geocentric
latitude for house calculations, topocentric positions of planets,
eclipses, etc.

Where latitude is an input parameter (or output parameter) in Swiss
Ephemeris functions, it is **always** geographic latitude. This is the
latitude found in Atlases and Google Earth.

If internally in a function a conversion to geocentric latitude is
required (because the 3-d point on the oblate Earth is needed), this is
done automatically.

For such conversions, the Swiss Ephemeris uses an ellipsoid for the form
of the Earth. It does not use the irregular geoid. This can result in an
altitude error of up to 500 meters, or error of the topocentric Moon of
up to 0.3 arc seconds.

Astrologers who claim that for computing the ascendant or houses one
needs geocentric latitude are mistaken. The flattening of the Earth does
not play a part in house calculations. Geographic latitude should
**always** be used with house calculations.

# 15 House cusp calculation

## 15.1 swe_house_name()

```
/* returns the name of the house method, maximum 40 chars */
char *swe_house_name(
  int hsys); /* house method, ascii code of one of the letters PKORCAEVXHTBG */
```

## 15.2 swe_houses()

[]{#Hlk477861239}

```
/* house cusps, ascendant and MC */
int swe_houses(
  double tjd_ut, /* Julian day number, UT */
  double geolat, /* geographic latitude, in degrees */
  double geolon, /* geographic longitude, in degrees
  * eastern longitude is positive,
  * western longitude is negative,
  * northern latitude is positive,
  * southern latitude is negative */
  int hsys, /* house method, ascii code of one of the letters documented below */
  double *cusps, /* array for 13 (or 37 for hsys G) doubles, explained further below */
  double *ascmc); /* array for 10 doubles, explained further below */
```

## 15.3 swe_houses_armc() and swe_houses_armc_ex2()

[]{#Hlk477861854}

```
int swe_houses_armc(
  double armc, /* ARMC */
  double geolat, /* geographic latitude, in degrees */
  double eps, /* ecliptic obliquity, in degrees */
  int hsys, /* house method, ascii code of one of the letters documented below */
  double *cusps, /* array for 13 (or 37 for hsys G) doubles, explained further below */
  double *ascmc); /* array for 10 doubles, explained further below */
int swe_houses_armc_ex2(
  double armc, /* ARMC */
  double geolat, /* geographic latitude, in degrees */
  double eps, /* ecliptic obliquity, in degrees */
  int hsys, /* house method, ascii code of one of the letters documented below */
  double *cusps, /* array for 13 (or 37 for hsys G) doubles, explained further below */
  double *ascmc, /* array for 10 doubles, explained further below */
  double *cusp_speed,
  double *ascmc_speed,
  char *serr):
```

## 15.4 swe_houses_ex() and swe_houses_ex2()

[]{#Hlk477861861}

```
/* extended function; to compute tropical or sidereal positions of house cusps */
int swe_houses_ex(
  double tjd_ut, /* Julian day number, UT */
  int32 iflag, /* 0 or SEFLG_SIDEREAL or SEFLG_RADIANS or SEFLG_NONUT */
  double geolat, /* geographic latitude, in degrees */
  double geolon, /* geographic longitude, in degrees
  * eastern longitude is positive,
  * western longitude is negative,
  * northern latitude is positive,
  * southern latitude is negative */
  int hsys, /* house method, one-letter case sensitive code (list, see further below) */
  double *cusps, /* array for 13 (or 37 for hsys G) doubles, explained further below */
  double *ascmc); /* array for 10 doubles, explained further below */
/* extended function swe_houses_ex2():
* This function has the advantage that it also returns the speeds
* (daily motions) of the ascendant, midheaven and house cusps.
* In addition, it can return an error message or warning.
*/
int swe_houses_ex2(
  double tjd_ut, /* Julian day number, UT */
  int32 iflag, /* 0 or SEFLG_SIDEREAL or SEFLG_RADIANS or SEFLG_NONUT */
  double geolat, /* geographic latitude, in degrees */
  double geolon, /* geographic longitude, in degrees
  * eastern longitude is positive,
  * western longitude is negative,
  * northern latitude is positive,
  * southern latitude is negative */
  int hsys, /* house method, one-letter case sensitive code (list, see further below) */
  double *cusps, /* array for 13 (or 37 for hsys G) doubles, explained further below */
  double *ascmc, /* array for 10 doubles, explained further below */
  double *cusp_speed, /* like cusps */
  double *ascmc_speed, /* like ascmc */
  char *serr);
```

**Note** that in all these functions `tjd_ut` must be Universal Time.

Also **note** that the array cusps must provide space for **13 doubles**
(declare as `cusp[13]`), otherwise you risk a program crash.

With house system 'G' (Gauquelin sector cusps), declare it as
`cusp[37]`. With house system 'G', the cusp numbering is in clockwise
direction.

Output and input parameters:

The first array element **`cusps[0]`** is always 0, the twelve houses
follow **in `cusps[1]` .. \[12\]**, the reason being that arrays in C
begin with the index 0. The indices are therefore:

> []{#Hlk477862529 .anchor}`cusps[0]` = 0

-   `cusps[1]` = house 1
-   `cusps[2]` = house 2

etc.

In the array **`ascmc`**, the function returns the following values:

> []{#Hlk477862569 .anchor}`ascmc[0]` = Ascendant

-   `ascmc[1]` = MC
-   `ascmc[2]` = ARMC
-   `ascmc[3]` = Vertex
-   `ascmc[4]` = \"equatorial ascendant\"
-   `ascmc[5]` = \"co-ascendant\" (Walter Koch)
-   `ascmc[6]` = \"co-ascendant\" (Michael Munkasey)
-   `ascmc[7]` = \"polar ascendant\" (M. Munkasey)

The following defines can be used to find these values:

```
  #define SE_ASC 0
  #define SE_MC 1
  #define SE_ARMC 2
  #define SE_VERTEX 3
  #define SE_EQUASC 4 /* "equatorial ascendant" */
  #define SE_COASC1 5 /* "co-ascendant" (W. Koch) */
  #define SE_COASC2 6 /* "co-ascendant" (M. Munkasey) */
  #define SE_POLASC 7 /* "polar ascendant" (M. Munkasey) */
  #define SE_NASCMC 8
```

**`ascmc`** must be an array of **10 doubles**. **`ascmc`\[8\... 9\]** are 0
and may be used for additional points in future releases.

The codes **`hsys`** of the most important house methods are:

[]{#Hlk477862719}

```
hsys = 'P' Placidus
'K' Koch
'O' Porphyrius
'R' Regiomontanus
'C' Campanus
'A' or 'E' Equal (cusp 1 is Ascendant)
'W' Whole sign
```

The complete list of house methods in alphabetical order is:

```
hsys = 'B' Alcabitus
'Y' APC houses
'X' Axial rotation system / Meridian system / Zariel
'H' Azimuthal or horizontal system
'C' Campanus
'F' Carter "Poli-Equatorial"
'A' or 'E' Equal (cusp 1 is Ascendant)
'D' Equal MC (cusp 10 is MC)
'N' Equal/1=Aries
'G' Gauquelin sector
Goelzer -> Krusinski
Horizontal system -> Azimuthal system
'I' Sunshine (Makransky, solution Treindl)
'i' Sunshine (Makransky, solution Makransky)
'K' Koch
'U' Krusinski-Pisa-Goelzer
Meridian system -> axial rotation
'M' Morinus
Neo-Porphyry -> Pullen SD
Pisa -> Krusinski
'P' Placidus
Poli-Equatorial -> Carter
'T' Polich/Page ("topocentric" system)
'O' Porphyrius
'L' Pullen SD (sinusoidal delta) -- ex Neo-Porphyry
'Q' Pullen SR (sinusoidal ratio)
'R' Regiomontanus
'S' Sripati
"Topocentric" system -> Polich/Page
'V' Vehlow equal (Asc. in middle of house 1)
'W' Whole sign
Zariel -> Axial rotation system
```

A letter that is not in this list gives Placidus houses: the functions
return OK (0) without an error message, and [swe_house_name()]{.fn}
returns "Placidus".

The extended house functions [swe_houses_ex()]{.fn} and
[swe_houses_ex2()]{.fn} do exactly the same calculations as
[swe_houses()]{.fn}. The difference is that the extended functions have a
parameter `iflag`, which can be set to `SEFLG_SIDEREAL`, if sidereal house
positions are wanted. The house function returns data based on the
**true** equator and equinox of date. If the flag `SEFLG_NONUT` is set,
then the house cusps will be based on the **mean** equator and equinox
of date. However, we recommend to use the true equator and equinox. The
function [swe_houses_ex2()]{.fn} also provides the speeds ("daily motions")
of the house cusps and additional points. They are the motions caused by
the rotation of the Earth (of the ARMC), with the obliquity and, for the
Sunshine houses (I, i), the declination of the Sun held fixed; the true
daily motion of the Sunshine cusps differs from them by up to 0.7 degree
per day at latitude 60 (0.2 at latitude 50).

Before calling [swe_houses_ex()]{.fn} or [swe_houses_ex()]{.fn} for sidereal
house positions, the sidereal mode can be set by calling the function
[swe_set_sid_mode()]{.fn}. If this is not done, the default sidereal mode,
i.e. the Fagan/Bradley ayanamsha, will be used.

The function [swe_houses()]{.fn}, [swe_houses_ex()]{.fn}, and
[swe_houses_ex2()]{.fn} are most comfortable, as long as houses are to be
calculated *for a given date and geographic position*. Sometimes,
however, one will need to compute houses *from a given ARMC*, e.g. with
the composite horoscope, which has no date, only a composite ARMC which
is computed from two natal ARMCs. In this case, the function
[swe_houses_armc()]{.fn} or [swe_houses_armc_ex2()]{.fn} can be used. Since
these functions require the ecliptic obliquity eps, []{#Hlk477862144
.anchor}you will probably want to calculate a composite value for this
parameter also. To do this, one has to call [swe_calc()]{.fn} with `ipl` =
`SE_ECL_NUT` for both birth dates and then calculate the average of both
eps.

"Sunshine" or Makransky houses require a special handling with the
function [swe_houses_armc()]{.fn} or [swe_houses_armc_ex2()]{.fn}. The house
system requires as a parameter the declination of the Sun. The user has
to calculate the declination of the Sun and save it in the variable
`ascmc`\[9\]. For house cusps of a composite chart, one has to calculate
the composite declination of the Sun (= average of the declinations of
the natal Suns).

There is no extended function for [swe_houses_armc()]{.fn}. Therefore, if
one wants to []{#Hlk477862421 .anchor}compute such exotic things as the
house cusps of a sidereal composite chart, the procedure will be more
complicated:

```
/* sidereal composite house computation; with true epsilon, but without nutation in longitude */
swe_calc_ut(tjd_ut1, SE_ECL_NUT, 0, x1, serr);
swe_calc_ut(tjd_ut2, SE_ECL_NUT, 0, x2, serr);
armc1 = swe_sidtime(tjd_ut1) * 15;
armc2 = swe_sidtime(tjd_ut2) * 15;
armc_comp = composite(armc1, armc2); /* this is a function created by the user */
eps_comp = (x1[0] + x2[0]) / 2;
// ayanamsha for the middle of the two birth days.
// alternatively, one could take the mean ayanamsha of the two birth dates.
// the difference will be microscopic.
tjd_comp = (tjd_ut1 + tjd_ut2) / 2;
retval = swe_get_ayanamsa_ex_ut(tjd_comp, iflag, &aya, serr);
swe_houses_armc(armc_comp, geolat, eps_comp, hsys, cusps, ascmc);
for (i = 1; i <= 12; i++)
cusp[i] = swe_degnorm(cusp[i] -- aya);
for (i = 0; i < 10; i++)
ascmc[i] = swe_degnorm(asc_mc[i] -- aya);
```

Or if you want to calculate sidereal progressions, do as follows:

-   calculate the tropical `radix_armc`;

-   `radix_armc` + `direction_arc` = `directed_armc`;

-   use [swe_houses_armc]{.fn}(`directed_armc`, \...) or
    [swe_houses_armc_ex2()]{.fn} for the house cusps;

-   subtract ayanamsha ([swe_get_ayanamsa_ex_ut()]{.fn}) from the values.

Placidus and Koch []{#Hlk477864194 .anchor}house cusps as well as
Gauquelin sectors **cannot be computed beyond the polar circle**. In
such cases, [swe_houses()]{.fn} switches to Porphyry houses (each quadrant
is divided into three equal parts) and returns the error code `ERR`. In
addition, Sunshine houses may fail, e.g. when required for a date which
is outside the time range of our solar ephemeris. Here, also, Porphyry
houses will be provided.

The house method codes are actually case sensitive. At the moment, there
still are no lowercase house method codes, and if a lowercase code is
given to the function, it will be converted to uppercase. However, in
future releases, lower case codes may be used for new house methods. In
such cases, lower and uppercase won't be equivalent anymore.

The []{#Hlk477861184 .anchor}**Vertex** is the point on the ecliptic
that is located in precise western direction. The opposition of the
Vertex is the **Antivertex,** the ecliptic east point.

# 16 House position of a planet: swe_house_pos()

To compute the house position of a given body for a given ARMC, you may
use:

[]{#Hlk477862955}

```
double swe_house_pos(
  double armc, /* ARMC */
  double geolat, /* geographic latitude, in degrees */
  double eps, /* ecliptic obliquity, in degrees */
  int hsys, /* house method, one of the letters PKRCAV */
  double *xpin, /* array of 2 doubles: ecl. longitude and latitude of the planet */
  char *serr); /* return area for error or warning message */
```

The variables **`armc`**, **`geolat`**, **eps,** and **`xpin[0]`** and
**`xpin[1]`** (ecliptic longitude and latitude of the planet) must be in
degrees. **`serr`** must, as usually, point to a character array of 256
byte.

The function returns a value between 1.0 and 12.999999, indicating in
which house a planet is and how far from its cusp it is.

With house system 'G' (Gauquelin sectors), a value between 1.0 and
36.9999999 is returned. Note that, while all other house systems number
house cusps in counterclockwise direction, Gauquelin sectors are
numbered in clockwise direction.

With []{#Hlk477864273 .anchor}Koch houses, the function sometimes
returns 0, if the computation was not possible. This happens most often
in polar regions, but it can happen at latitudes **below 66°33'** as
well, e.g. if a body has a high declination and falls within the
circumpolar sky. With circumpolar fixed stars (or asteroids) a Koch
house position may be impossible at any geographic location except on
the equator.

The user must decide how to deal with this situation.

You can use the house positions returned by this function for house
horoscopes (or "mundane" positions). For this, you have to transform it
into a value between 0 and 360 degrees. Subtract 1 from the house number
and multiply it with 30, or `mund_pos` = (hpos -- 1) \* 30.

You will realize that house positions computed like this, e.g. for the
Koch houses, will not agree exactly with the ones that you get applying
the Huber \"hand calculation\" method. If you want a better agreement,
set the ecliptic latitude **`xpin[1]` = 0**. Remaining differences
result from the fact that Huber's hand calculation is a simplification,
whereas our computation is geometrically accurate.

Currently, geometrically correct house positions are provided for the
following house methods:

```
P Placidus, K Koch, C Campanus, R Regiomontanus, U Krusinski,
A/E Equal, V Vehlow, W Whole Signs, D Equal/MC, N Equal/Zodiac,
O Porphyry, B Alcabitius, X Meridian, F Carter, M Morinus,
T Polich/Page, H Horizon, G Gauquelin.
```

A simplified house position (`distance_from_cusp` / `house_size`) is
currently provided for the following house methods:

```
Y APC houses, L Pullen SD, Q Pullen SR, I Sunshine, S Sripati.
```

This function requires TROPICAL positions in `xpin`. SIDEREAL house
positions are identical to tropical ones in the following cases:

-   If the traditional method is used to compute sidereal planets
    (`sid_pos` = `trop_pos` -- ayanamsha). Here the function
    [swe_house_pos()]{.fn} works for all house systems.

-   If a non-traditional method (projection to the ecliptic of `t0` or to
    the solar system rotation plane) is used and the definition of the
    house system does not depend on the ecliptic. This is the case with
    Campanus, Regiomontanus, Placidus, Azimuth houses, axial rotation
    houses. It is **not** the case with equal houses, Porphyry and Koch
    houses. You have to compute equal and Porphyry house positions on
    your own. []{#Hlk477864373 .anchor}**We recommend to avoid Koch**
    houses here. Sidereal Koch houses make no sense with these sidereal
    algorithms.

## 16.1 Calculating the Gauquelin sector position of a planet with swe_house_pos() or swe_gauquelin_sector()

For general information on Gauquelin sectors, read the sections
"Gauquelin sectors" and "Gauquelin sector position of a planet" in the
documentation file swisseph3.pdf.

There are two functions that can be used to calculate Gauquelin sectors:

-   [swe_house_pos()]{.fn}. Full details about this function are presented
    in the previous section. To calculate Gauquelin sectors, the
    parameter `hsys` must be set to \'G\' (Gauquelin sectors). This
    function will then return the sector position as a value between 1.0
    and 36.9999999. Note that Gauquelin sectors are numbered in
    clockwise direction, unlike all other house systems.

-   [swe_gauquelin_sector()]{.fn} - detailed below.

```
int32 swe_gauquelin_sector(
  double tjd_ut, /* input time (UT) */
  int32 ipl, /* planet number, if planet, or moon
  * ipl is ignored if the following parameter (starname) is set */
  char *starname, /* star name, if star */
  int32 iflag, /* flag for ephemeris and SEFLG_TOPOCTR */
  int32 imeth, /* method: 0 = with lat., 1 = without lat.,
  * 2 = from rise/set, 3 = from rise/set with refraction */
  double *geopos, /* array of three doubles containing
  * geograph. long., lat., height of observer */
  double atpress, /* atmospheric pressure, only useful with imeth = 3;
  * if 0, default = 1013.25 mbar is used*/
  double attemp, /* atmospheric temperature in degrees Celsius, only useful with imeth = 3 */
  double *dgsect, /* return address for Gauquelin sector position */
  char *serr); /* return address for error message */
```

This function returns `OK` or `ERR` (-1). It returns an error in a number of
cases, for example circumpolar bodies with `imeth`=2. As with other SE
functions, if there is an error, an error message is written to `serr`.
`dgsect` is used to obtain the Gauquelin sector position as a value
between 1.0 and 36.9999999. Gauquelin sectors are numbered in clockwise
direction.

There are six methods of computing the Gauquelin sector position of a
planet:

1.  Sector positions from ecliptical longitude AND latitude:

There are two ways of doing this:

-   Call [swe_house_pos()]{.fn} with `hsys` = \'G\', `xpin[0]` = ecliptical
    longitude of planet, and `xpin[1]` = ecliptical latitude. This
    function returns the sector position as a value between 1.0 and
    36.9999999.

-   Call [swe_gauquelin_sector()]{.fn} with `imeth` = 0. This is less
    efficient than swe_house_pos because it recalculates the whole
    planet whereas [swe_house_pos()]{.fn} has an input array for ecliptical
    positions calculated before.

2.  Sector positions computed from ecliptical longitudes without
    ecliptical latitudes:

There are two ways of doing this:

-   Call [swe_house_pos()]{.fn} with `hsys` = \'G\', `xpin[0]` = ecl.
    longitude of planet, and `xpin[1]` = 0. This function returns the
    sector position as a value between 1.0 and 36.9999999.

-   Call [swe_gauquelin_sector()]{.fn} with `imeth` = 1. Again this is less
    efficient than [swe_house_pos]{.fn}.

3.  Sector positions of a planet from rising and setting times of
    planets.

The rising and setting of the disk center is used:

-   Call [swe_gauquelin_sector()]{.fn} with `imeth` = 2.

4.  Sector positions of a planet from rising and setting times of
    planets, taking into account atmospheric refraction.

The rising and setting of the disk center is used:

-   Call [swe_gauquelin_sector()]{.fn} with `imeth` = 3.

5.  Sector positions of a planet from rising and setting times of
    planets.

The rising and setting of the disk edge is used:

-   Call [swe_gauquelin_sector()]{.fn} with `imeth` = 4.

6.  Sector positions of a planet from rising and setting times of
    planets, taking into account atmospheric refraction.

The rising and setting of the disk edge is used:

-   Call [swe_gauquelin_sector()]{.fn} with `imeth` = 5.

# 17 Sidereal time with swe_sidtime() and swe_sidtime0()

The sidereal time is computed inside the [houses()]{.fn} function and
returned via the variable []{#Hlk477864589 .anchor}`armc`. It is measured
in degrees. To get sidereal time in hours, divide `armc` by 15.

If sidereal time is required separately from house calculation, two
functions are available. The second version requires obliquity and
nutation to be given in the function call; the first function computes
them internally. Both return sidereal time at the Greenwich Meridian,
measured in hours.

[]{#Hlk477864660}

```
double swe_sidtime(
  double tjd_ut); /* Julian day number, UT */
```

[]{#Hlk477864667}

```
double swe_sidtime0(
  double tjd_ut, /* Julian day number, UT */
  double eps, /* obliquity of ecliptic, in degrees */
  double nut); /* nutation in longitude, in degrees */
```

# 18 Summary of SWISSEPH functions

## 18.1 Calculation of planets and stars

### 18.1.1 Planets, moon, asteroids, lunar nodes, apogees, fictitious bodies

```
// planetary positions from UT
int32 swe_calc_ut(
  double tjd_ut, /* Julian day number, Universal Time */
  int32 ipl, /* planet number */
  int32 iflag, /* flag bits */
  double *xx, /* target address for 6 position values: longitude, latitude, distance, * long. speed, lat. speed, dist. speed */
  char *serr); /* 256 bytes for error string */
// planetary positions from TT
int32 swe_calc(
  double tjd_et, /* Julian day number, Ephemeris Time */
  int32 ipl, /* planet number */
  int32 iflag, /* flag bits */
  double *xx, /* target address for 6 position values: longitude, latitude, distance, *long. speed, lat. speed, dist. speed */
  char *serr); /* 256 bytes for error string */
// planetary positions, planetocentric, from TT
int32 swe_calc_pctr(
  double tjd, // input julian day number in TT
  int32 ipl, // target object
  int32 iplctr, // center object
  int32 iflag, /* flag bits, as with swe_calc() */
  double *xxret,
  char *serr);
// positions of planetary nodes and aspides from UT
int32 swe_nod_aps_ut(
  double tjd_ut, /* Julian day number, Universal Time */
  int32 ipl, /* planet number */
  int32 iflag, /* flag bits */
  int32 method, /* method SE_NODBIT_... (see docu above) */
  double *xnasc, /* target address for 6 position values for ascending node (cf. swe_calc()*/
  double *xndsc, /* target address for 6 position values for descending node (cf. swe_calc()*/
  double *xperi, /* target address for 6 position values for perihelion (cf. swe_calc()*/
  double *xaphe, /* target address for 6 position values for aphelion (cf. swe_calc()*/
  char *serr);
// positions of planetary nodes and aspides from TT
int32 swe_nod_aps(
  double tjd_et, /* Julian day number, Ephemeris Time */
  int32 ipl, /* planet number */
  int32 iflag, /* flag bits */
  int32 method, /* method SE_NODBIT_... (see docu above) */
  double *xnasc, /* target address for 6 position values for ascending node (cf. swe_calc()*/
  double *xndsc, /* target address for 6 position values for descending node (cf. swe_calc()*/
  double *xperi, /* target address for 6 position values for perihelion (cf. swe_calc()*/
  double *xaphe, /* target address for 6 position values for aphelion (cf. swe_calc()*/
  char *serr);
```

### 18.1.2 Fixed stars

```
// positions of fixed stars from UT, faster function if many stars are calculated
int32 swe_fixstar2_ut(
  char *star, /* star name, returned star name 81 bytes */
  double tjd_ut, /* Julian day number, Universal Time */
  int32 iflag, /* flag bits */
  double *xx, /* target address for 6 position values: longitude, latitude, distance, *long. speed, lat. speed, dist. speed */
  char *serr); /* 256 bytes for error string */
// positions of fixed stars from TT, faster function if many stars are calculated
int32 swe_fixstar2(
  char *star, /* star name, returned star name 81 bytes */
  double tjd_et, /* Julian day number, Ephemeris Time */
  int32 iflag, /* flag bits */
  double *xx, /* target address for 6 position values: longitude, latitude, distance, *long. speed, lat. speed, dist. speed */
  char *serr); /* 256 bytes for error string */
// positions of fixed stars from UT, faster function if single stars are calculated
int32 swe_fixstar_ut(
  char *star, /* star name, returned star name 41 bytes */
  double tjd_ut, /* Julian day number, Universal Time */
  int32 iflag, /* flag bits */
  double *xx, /* target address for 6 position values: longitude, latitude, distance, *long. speed, lat. speed, dist. speed */
  char *serr); /* 256 bytes for error string */
// positions of fixed stars from TT, faster function if single stars are calculated
int32 swe_fixstar(
  char *star, /* star name, returned star name 41 bytes */
  double tjd_et, /* Julian day number, Ephemeris Time */
  int32 iflag, /* flag bits */
  double *xx, /* target address for 6 position values: longitude, latitude, distance, *long. speed, lat. speed, dist. speed */
  char *serr); /* 256 bytes for error string */
// get the magnitude of a fixed star
int32 swe_fixstar2_mag(
  char *star,
  double* mag,
  char* serr);
int32 swe_fixstar_mag(
  char *star,
  double* mag,
  char* serr);
```

### 18.1.3 Set the geographic location for topocentric planet computation

```
void swe_set_topo(
  double geolon, /* geographic longitude */
  double geolat, /* geographic latitude
  * eastern longitude is positive,
  * western longitude is negative,
  * northern latitude is positive,
  * southern latitude is negative */
  double altitude); /* altitude above sea */
```

### 18.1.4 Set the sidereal mode and get ayanamsha values

```
void swe_set_sid_mode(
  int32 sid_mode,
  double t0, /* reference epoch */
  double ayan_t0); /* initial ayanamsha at t0 */
/* The function calculates ayanamsha for a given date in UT.
* The return value is either the ephemeris flag used or ERR (-1) */
int32 swe_get_ayanamsa_ex_ut(
  double tjd_ut, /* Julian day number in UT */
  int32 ephe_flag, /* ephemeris flag, one of SEFLG_SWIEPH, SEFLG_JPLEPH */
  double *daya, /* output: ayanamsha value (pointer to double) */
  char *serr); /* output: error message or warning (pointer to string) */
/* The function calculates ayanamsha for a given date in ET/TT.
* The return value is either the ephemeris flag used or ERR (-1) */
int32 swe_get_ayanamsa_ex(
  double tjd_ut, /* Julian day number in ET/TT */
  int32 ephe_flag, /* ephemeris flag, one of SEFLG_SWIEPH, SEFLG_JPLEPH */
  double *daya, /* output: ayanamsha value (pointer to double) */
  char *serr); /* output: error message or warning (pointer to string) */
/* to get the ayanamsha for a date in UT, old function, better use swe_get_ayanamsa_ex_ut() */
double swe_get_ayanamsa_ut(double tjd_ut);
/* to get the ayanamsha for a date in ET/TT, old function, better use swe_get_ayanamsa_ex() */
double swe_get_ayanamsa(double tjd_et);
// find the name of an ayanamsha
const char *swe_get_ayanamsa_name(int32 isidmode)
```

## 18.2 Eclipses and planetary phenomena

### 18.2.1 Find the next eclipse for a given geographic position

```
int32 swe_sol_eclipse_when_loc(
  double tjd_start, /* start date for search, Jul. day UT */
  int32 ifl, /* ephemeris flag */
  double *geopos, /* 3 doubles for geo. lon, lat, height */
  * eastern longitude is positive,
  * western longitude is negative,
  * northern latitude is positive,
  * southern latitude is negative */
  double *tret, /* return array, 10 doubles, see below */
  double *attr, /* return array, 20 doubles, see below */
  AS_BOOL backward, /* TRUE, if backward search */
  char *serr); /* return error string */
```

### 18.2.2 Find the next eclipse globally

```
int32 swe_sol_eclipse_when_glob(
  double tjd_start, /* start date for search, Jul. day UT */
  int32 ifl, /* ephemeris flag */
  int32 ifltype, /* eclipse type wanted: SE_ECL_TOTAL etc. */
  double *tret, /* return array, 10 doubles, see below */
  AS_BOOL backward, /* TRUE, if backward search */
  char *serr); /* return error string */
```

### 18.2.3 Compute the attributes of a solar eclipse for a given tjd, geographic long., latit. and height

```
int32 swe_sol_eclipse_how(
  double tjd_ut, /* time, Jul. day UT */
  int32 ifl, /* ephemeris flag */
  double *geopos, /* geogr. longitude, latitude, height */
  * eastern longitude is positive,
  * western longitude is negative,
  * northern latitude is positive,
  * southern latitude is negative */
  double *attr, /* return array, 20 doubles, see below */
  char *serr); /* return error string */
```

### 18.2.4 Find out the geographic position where a central eclipse is central or a non-central one maximal

```
int32 swe_sol_eclipse_where(
  double tjd_ut, /* time, Jul. day UT */
  int32 ifl, /* ephemeris flag */
  double *geopos, /* return array, 2 doubles, geo. long. and lat. */
  * eastern longitude is positive,
  * western longitude is negative,
  * northern latitude is positive,
  * southern latitude is negative */
  double *attr, /* return array, 20 doubles, see below */
  char *serr); /* return error string */
```

or

```
int32 swe_lun_occult_where(
  double tjd_ut, /* time, Jul. day UT */
  int32 ipl, /* planet number */
  char* starname, /* star name, must be NULL or "" if not a star */
  int32 ifl, /* ephemeris flag */
  double *geopos, /* return array, 2 doubles, geo. long. and lat.
  * eastern longitude is positive,
  * western longitude is negative,
  * northern latitude is positive,
  * southern latitude is negative */
  double *attr, /* return array, 20 doubles, see below */
  char *serr); /* return error string */
```

### 18.2.5 Find the next occultation of a body by the moon for a given geographic position

(can also be used for solar eclipses)

```
int32 swe_lun_occult_when_loc(
  double tjd_start, /* start date for search, Jul. day UT */
  int32 ipl, /* planet number */
  char* starname, /* star name, must be NULL or "" if not a star */
  int32 ifl, /* ephemeris flag */
  double *geopos, /* 3 doubles for geo. lon, lat, height
  * eastern longitude is positive,
  * western longitude is negative,
  * northern latitude is positive,
  * southern latitude is negative */
  double *tret, /* return array, 10 doubles, see below */
  double *attr, /* return array, 20 doubles, see below */
  AS_BOOL backward, /* TRUE, if backward search */
  char *serr); /* return error string */
```

### 18.2.6 Find the next occultation globally

(can also be used for solar eclipses)

```
int32 swe_lun_occult_when_glob(
  double tjd_start, /* start date for search, Jul. day UT */
  int32 ipl, /* planet number */
  char* starname, /* star name, must be NULL or "" if not a star */
  int32 ifl, /* ephemeris flag */
  int32 ifltype, /* eclipse type wanted */
  double *tret, /* return array, 10 doubles, see below */
  AS_BOOL backward, /* TRUE, if backward search */
  char *serr); /* return error string */
```

### 18.2.7 Find the next lunar eclipse observable from a geographic location

```
int32 swe_lun_eclipse_when_loc(
  double tjd_start, /* start date for search, Jul. day UT */
  int32 ifl, /* ephemeris flag */
  double *geopos, /* 3 doubles for geo. lon, lat, height
  * eastern longitude is positive,
  * western longitude is negative,
  * northern latitude is positive,
  * southern latitude is negative */
  double *tret, /* return array, 10 doubles, see below */
  double *attr, /* return array, 20 doubles, see below */
  AS_BOOL backward, /* TRUE, if backward search */
  char *serr); /* return error string */
```

### 18.2.8 Find the next lunar eclipse, global function

```
int32 swe_lun_eclipse_when(
  double tjd_start, /* start date for search, Jul. day UT */
  int32 ifl, /* ephemeris flag */
  int32 ifltype, /* eclipse type wanted: SE_ECL_TOTAL etc. */
  double *tret, /* return array, 10 doubles, see below */
  AS_BOOL backward, /* TRUE, if backward search */
  char *serr); /* return error string */
```

### 18.2.9 Compute the attributes of a lunar eclipse at a given time

```
int32 swe_lun_eclipse_how(
  double tjd_ut, /* time, Jul. day UT */
  int32 ifl, /* ephemeris flag */
  double *geopos, /* input array, geopos, geolon, geoheight */
  * eastern longitude is positive,
  * western longitude is negative,
  * northern latitude is positive,
  * southern latitude is negative */
  double *attr, /* return array, 20 doubles, see below */
  char *serr); /* return error string */
```

### 18.2.10 Compute risings, settings and meridian transits of a body

```
int32 swe_rise_trans(
  double tjd_ut, /* search after this time (UT) */
  int32 ipl, /* planet number, if planet or moon */
  char *starname, /* star name, if star */
  int32 epheflag, /* ephemeris flag */
  int32 rsmi, /* integer specifying that rise, set, or one of the two meridian transits is wanted. see definition below */
  double *geopos, /* array of three doubles containing geograph. long., lat., height of observer */
  double atpress, /* atmospheric pressure in mbar/hPa */
  double attemp, /* atmospheric temperature in deg. C */
  double *tret, /* return address (double) for rise time etc. */
  char *serr); /* return address for error message */
int32 swe_rise_trans_true_hor(
  double tjd_ut, /* search after this time (UT) */
  int32 ipl, /* planet number, if planet or moon */
  char *starname, /* star name, if star */
  int32 epheflag, /* ephemeris flag */
  int32 rsmi, /* integer specifying that rise, set, or one of the two meridian transits is wanted. see definition below */
  double *geopos, /* array of three doubles containing
  * geograph. long., lat., height of observer */
  double atpress, /* atmospheric pressure in mbar/hPa */
  double attemp, /* atmospheric temperature in deg. C */
  double horhgt, /* height of local horizon in deg at the point where the body rises or sets*/
  double *tret, /* return address (double) for rise time etc. */
  char *serr); /* return address for error message */
```

### 18.2.11 Compute heliacal risings and settings and related phenomena

```
int32 swe_heliacal_ut(
  double tjdstart, /* Julian day number of start date for the search of the heliacal event */
  double *dgeo /* geographic position (details below) */
  double *datm, /* atmospheric conditions (details below) */
  double *dobs, /* observer description (details below) */
  char *objectname, /* name string of fixed star or planet */
  int32 event_type, /* event type (details below) */
  int32 helflag, /* calculation flag, bitmap (details below) */
  double *dret, /* result: array of at least 50 doubles, of which 3 are used at the moment */
  char * serr); /* error string */
// details of heliacal risings/settings
double swe_heliacal_pheno_ut(
  double tjd_ut, /* Julian day number */
  double *dgeo, /* geographic position (details under swe_heliacal_ut() */
  double *datm, /* atmospheric conditions (details under swe_heliacal_ut()) */
  double *dobs, /* observer description (details under swe_heliacal_ut()) */
  char *objectname, /* name string of fixed star or planet */
  int32 event_type, /* event type (details under function swe_heliacal_ut()) */
  int32 helflag, /* calculation flag, bitmap (details under swe_heliacal_ut()) */
  double *darr, /* return array, declare array of 50 doubles */
  char *serr); /* error string */
// magnitude limit for visibility
double swe_vis_limit_mag(
  double tjdut, /* Julian day number */
  double *dgeo /* geographic position (details under swe_heliacal_ut() */
  double *datm, /* atmospheric conditions (details under swe_heliacal_ut()) */
  double *dobs, /* observer description (details under swe_heliacal_ut()) */
  char *objectname, /* name string of fixed star or planet */
  int32 helflag, /* calculation flag, bitmap (details under swe_heliacal_ut()) */
  double *dret, /* result: magnitude required of the object to be visible */
  char * serr); /* error string */
double swe_heliacal_pheno_ut(
  double tjd_ut, /* Julian day number */
  double *dgeo, /* geographic position (details under swe_heliacal_ut() */
  double *datm, /* atmospheric conditions (details under swe_heliacal_ut()) */
  double *dobs, /* observer description (details under swe_heliacal_ut()) */
  char *objectname, /* name string of fixed star or planet */
  int32 event_type, /* event type (details under function swe_heliacal_ut()) */
  int32 helflag, /* calculation flag, bitmap (details under swe_heliacal_ut()) */
  double *darr, /* return array, declare array of 50 doubles */
  char *serr); /* error string */
```

### 18.2.12 Compute planetary phenomena

```
int32 swe_pheno_ut(
  double tjd_ut, /* time Jul. Day UT */
  int32 ipl, /* planet number */
  int32 iflag, /* ephemeris flag */
  double *attr, /* return array, 20 doubles, see below */
  char *serr); /* return error string */
int32 swe_pheno(
  double tjd_et, /* time Jul. Day ET */
  int32 ipl, /* planet number */
  int32 iflag, /* ephemeris flag */
  double *attr, /* return array, 20 doubles, see below */
  char *serr); /* return error string */
```

### 18.2.13 Compute azimuth/altitude from ecliptic or equator

```
void swe_azalt(
  double tjd_ut, /* UT */
  int32 calc_flag, /* SE_ECL2HOR or SE_EQU2HOR */
  double *geopos, /* array of 3 doubles: geogr. long., lat., height */
  double atpress, /* atmospheric pressure in mbar (hPa) */
  double attemp, /* atmospheric temperature in degrees Celsius */
  double *xin, /* array of 3 doubles: position of body in either ecliptical or equatorial coordinates, depending on calc_flag */
  double *xaz); /* return array of 3 doubles, containing azimuth, true altitude, apparent altitude */
```

### 18.2.14 Compute ecliptic or equatorial positions from azimuth/altitude

```
void swe_azalt_rev(
  double tjd_ut,
  int32 calc_flag, /* either SE_HOR2ECL or SE_HOR2EQU */
  double *geopos, /* array of 3 doubles for geograph. pos. of observer */
  double *xin, /* array of 2 doubles for azimuth and true altitude of planet */
  double *xout); /* return array of 2 doubles for either ecliptic or equatorial coordinates, depending on calc_flag */
```

### 18.2.15 Compute refracted altitude from true altitude or reverse

```
double swe_refrac(
  double inalt,
  double atpress, /* atmospheric pressure in mbar (hPa) */
  double attemp, /* atmospheric temperature in degrees Celsius */
  int32 calc_flag); /* either SE_TRUE_TO_APP or SE_APP_TO_TRUE */
double swe_refrac_extended(
  double inalt, /* altitude of object above geometric horizon in degrees, where geometric horizon = plane perpendicular to gravity */
  double geoalt, /* altitude of observer above sea level in meters */
  double atpress, /* atmospheric pressure in mbar (hPa) */
  double attemp, /* atmospheric temperature in degrees Celsius */
  double lapse_rate, /* (dattemp/dgeoalt) = [°K/m] */
  int32 calc_flag, /* either SE_TRUE_TO_APP or SE_APP_TO_TRUE */
  double *dret); /* array of 4 doubles; declare 20 ! */
  * - dret[0] true altitude, if possible; otherwise input value
  * - dret[1] apparent altitude, if possible; otherwise input value
  * - dret[2] refraction
  * - dret[3] dip of the horizon
  /* either SE_TRUE_TO_APP or SE_APP_TO_TRUE */
```

### 18.2.16 Compute Kepler orbital elements of a planet or asteroid

```
int32 swe_get_orbital_elements(
  double tjd_et, // input date in TT (Julian day number)
  int32 ipl, // planet number
  int32 iflag, // flag bits, see detailed docu
  double *dret, // return values, see detailed docu
  char *serr);
```

### 18.2.17 Compute maximum/minimum/current distance of a planet or asteroid

```
int32 swe_orbit_max_min_true_distance(
  double tjd_et, // input date in TT (Julian day number)
  int32 ipl, // planet number
  int32 iflag, // flag bits, see detailed docu
  double *dmax, // return value: maximum distance based on osculating elements
  double *dmin, // return value: minimum distance based on osculating elements
  double *dtrue, // return value: current distance
  char *serr);
```

## 18.3 Date and time conversion

### 18.3.1 Delta T from Julian day number

```
/* Ephemeris time (ET) = Universal time (UT) + swe_deltat_ex(UT) */
double swe_deltat_ex(
  double tjd, /* Julian day number in ET/TT */
  int32 ephe_flag, /* ephemeris flag (one of SEFLG_SWIEPH, SEFLG_JPLEPH) */
  char *serr); /* error message or warning */
/* older function: */
/* Ephemeris time (ET) = Universal time (UT) + swe_deltat(UT) */
double swe_deltat(
  double tjd);
```

### 18.3.2 Julian day number from year, month, day, hour, with check whether date is legal

```
/* Return value: OK or ERR */
int swe_date_conversion(
  int y, int m, int d, /* year, month, day */
  double hour, /* hours (decimal, with fraction) */
  char c, /* calendar 'g'[regorian] | 'j'[ulian] */
  double *tjd); /* target address for Julian day */
```

### 18.3.3 Julian day number from year, month, day, hour

```
double swe_julday(
  int year,
  int month,
  int day,
  double hour,
  int gregflag); /* Gregorian calendar: 1, Julian calendar: 0 */
```

### 18.3.4 Year, month, day, hour from Julian day number

```
void swe_revjul(
  double tjd, /* Julian day number */
  int gregflag, /* Gregorian calendar: 1, Julian calendar: 0 */
  int *year, /* target addresses for year, etc. */
  int *month,
  int *day,
  double *hour);
```

### 18.3.5 Local civil time to UTC and UTC to local civil time

```
/* transform local civil time to UTC or UTC to local civil time
* input:
* iyear ... dsec date and time
* d_timezone timezone offset
* output:
* iyear_out ... dsec_out
*
* For time zones east of Greenwich, d_timezone is positive.
* For time zones west of Greenwich, d_timezone is negative.
*
* For conversion from local civil time to utc, use +d_timezone.
* For conversion from utc to local civil time, use -d_timezone.
*/
void swe_utc_time_zone(
  int32 iyear, int32 imonth, int32 iday,
  int32 ihour, int32 imin, double dsec,
  double d_timezone,
  int32 *iyear_out, int32 *imonth_out, int32 *iday_out,
  int32 *ihour_out, int32 *imin_out, double *dsec_out);
```

### 18.3.6 UTC to jd (TT and UT1)

```
/* input: date and time (UTC), calendar flag.
* output: an array of doubles with Julian Day number in ET (TT) and UT (UT1)
* an error message (on error)
* The function returns OK or ERR.
*/
int32 swe_utc_to_jd(
  int32 iyear, int32 imonth, int32 iday,
  int32 ihour, int32 imin, double dsec, /* NOTE: second is a decimal */
  int32 gregflag, /* Gregorian calendar: 1, Julian calendar: 0 */
  double *dret, /* return array, two doubles:
  * dret[0] = Julian day in ET (TT)
  * dret[1] = Julian day in UT (UT1) */
  char *serr); /* error string */
```

### 18.3.7 TT (ET) to UTC

```
/* input: Julian day number in ET (TT), calendar flag
* output: year, month, day, hour, min, sec in UTC */
void swe_jdet_to_utc(
  double tjd_et, /* Julian day number in ET (TT) */
  int32 gregflag, /* Gregorian calendar: 1, Julian calendar: 0 */
  int32 *iyear, int32 *imonth, int32 *iday,
  int32 *ihour, int32 *imin, double *dsec); /* NOTE: second is a decimal */
```

### 18.3.8 UT1 to UTC

```
/* input: Julian day number in UT (UT1), calendar flag
* output: year, month, day, hour, min, sec in UTC */
void swe_jdut1_to_utc(
  double tjd_ut, /* Julian day number in UT */
  int32 gregflag, /* Gregorian calendar: 1, Julian calendar: 0 */
  int32 *iyear, int32 *imonth, int32 *iday,
  int32 *ihour, int32 *imin, double *dsec); /* NOTE: second is a decimal */
```

### 18.3.9 Get tidal acceleration used in swe_deltat()

```
double swe_get_tid_acc(void);
```

### 18.3.10 Set tidal acceleration to be used in swe_deltat()

```
void swe_set_tid_acc(double t_acc);
```

### 18.3.11 Equation of time

```
/* function returns the difference between local apparent and local mean time.
e = LAT -- LMT. tjd_et is ephemeris time */
int swe_time_equ(
  double tjd_et,
  double *e,
  char *serr);
/* converts Local Mean Time (LMT) to Local Apparent Time (LAT) */
/* tjd_lmt and tjd_lat are a Julian day number
* geolon is geographic longitude, where eastern
* longitudes are positive, western ones negative */
int32 swe_lmt_to_lat(
  double tjd_lmt,
  double geolon,
  double *tjd_lat,
  char *serr);
/* converts Local Apparent Time (LAT) to Local Mean Time (LMT) */
int32 swe_lat_to_lmt(
  double tjd_lat,
  double geolon,
  double *tjd_lmt,
  char *serr);
```

## 18.4 Initialization, setup, and closing functions

### 18.4.1 Set directory path of ephemeris files

```
void swe_set_ephe_path(char *path);
/* set name of JPL ephemeris file */
void swe_set_jpl_file(char *fname);
/* close Swiss Ephemeris */
void swe_close(void);
/* find out version number of your Swiss Ephemeris version */
char *swe_version(char *svers);
/* svers is a string variable with sufficient space to contain the version number (255 char) */
/* find out the library path of the DLL or executable */
char *swe_get_library_path(char *spath);
/* spath is a string variable with sufficient space to contain the library path (255 char) */
/* find out start and end date of *se1 ephemeris file after a call of swe_calc() */
const char *CALL_CONV swe_get_current_file_data(
  int ifno,
  double *tfstart,
  double *tfend,
  int *denum);
```

## 18.5 House calculation

### 18.5.1 Sidereal time

```
double swe_sidtime(double tjd_ut); /* Julian day number, UT */
double swe_sidtime0(
  double tjd_ut, /* Julian day number, UT */
  double eps, /* obliquity of ecliptic, in degrees */
  double nut); /* nutation, in degrees */
```

### 18.5.2 Name of a house method

```
char * swe_house_name(
  int hsys); /* house method, ascii code of one of the letters PKORCAEVXHTBG */
```

### 18.5.3 House cusps, ascendant and MC

```
int swe_houses(
  double tjd_ut, /* Julian day number, UT */
  double geolat, /* geographic latitude, in degrees */
  double geolon, /* geographic longitude, in degrees,
  * eastern longitude is positive,
  * western longitude is negative,
  * northern latitude is positive,
  * southern latitude is negative */
  int hsys, /* house method, one of the letters PKRCAV */
  double* cusps, /* array for 13 doubles */
  double* ascmc); /* array for 10 doubles */
```

### 18.5.4 Extended house function; to compute tropical or sidereal positions

```
int swe_houses_ex(
  double tjd_ut, /* Julian day number, UT */
  int32 iflag, /* 0 or SEFLG_SIDEREAL or SEFLG_RADIANS */
  double geolat, /* geographic latitude, in degrees */
  double geolon, /* geographic longitude, in degrees
  * eastern longitude is positive,
  * western longitude is negative,
  * northern latitude is positive,
  * southern latitude is negative */
  int hsys, /* house method, one of the letters PKRCAV */
  double* cusps, /* array for 13 doubles */
  double* ascmc); /* array for 10 doubles */
int swe_houses_ex2(
  double tjd_ut, /* Julian day number, UT */
  int32 iflag, /* 0 or SEFLG_SIDEREAL or SEFLG_RADIANS or SEFLG_NONUT */
  double geolat, /* geographic latitude, in degrees */
  double geolon, /* geographic longitude, in degrees
  * eastern longitude is positive,
  * western longitude is negative,
  * northern latitude is positive,
  * southern latitude is negative */
  int hsys, /* house method, one-letter case sensitive code (list, see further below) */
  double *cusps, /* array for 13 (or 37 for system G) doubles, explained further below */
  double *ascmc, /* array for 10 doubles, explained further below */
  double *cusp_speed, /* like cusps */
  double *ascmc_speed, /* like ascmc */
  char *serr);
int swe_houses_armc(
  double armc, /* ARMC */
  double geolat, /* geographic latitude, in degrees */
  double eps, /* ecliptic obliquity, in degrees */
  int hsys, /* house method, one of the letters PKRCAV */
  double *cusps, /* array for 13 doubles */
  double *ascmc); /* array for 10 doubles */
int swe_houses_armc_ex2(
  double armc, /* ARMC */
  double geolat, /* geographic latitude, in degrees */
  double eps, /* ecliptic obliquity, in degrees */
  int hsys, /* house method, ascii code of one of the letters documented below */
  double *cusps, /* array for 13 (or 37 for system G) doubles, explained further below */
  double *ascmc, /* array for 10 doubles, explained further below */
  double *cusp_speed,
  double *ascmc_speed,
  char *serr):
```

### 18.5.5 Get the house position of a celestial point

```
double swe_house_pos(
  double armc, /* ARMC */
  double geolat, /* geographic latitude, in degrees
  * eastern longitude is positive,
  * western longitude is negative,
  * northern latitude is positive,
  * southern latitude is negative */
  double eps, /* ecliptic obliquity, in degrees */
  int hsys, /* house method, one of the letters PKRCAV */
  double *xpin, /* array of 2 doubles: ecl. longitude and latitude of the planet */
  char *serr); /* return area for error or warning message */
```

### 18.5.6 Get the Gauquelin sector position for a body

```
double swe_gauquelin_sector(
  double tjd_ut, /* search after this time (UT) */
  int32 ipl, /* planet number, if planet, or moon */
  char *starname, /* star name, if star */
  int32 iflag, /* flag for ephemeris and SEFLG_TOPOCTR */
  int32 imeth, /* method: 0 = with lat., 1 = without lat.,
  /* 2 = from rise/set, 3 = from rise/set with refraction */
  double *geopos, /* array of three doubles containing
  * geograph. long., lat., height of observer */
  double atpress, /* atmospheric pressure, only useful with imeth = 3;
  * if 0, default = 1013.25 mbar is used*/
  double attemp, /* atmospheric temperature in degrees Celsius, only useful with imeth = 3 */
  double *dgsect, /* return address for Gauquelin sector position */
  char *serr); /* return address for error message */
```

## 18.6 Auxiliary functions

### 18.6.1 swe_cotrans(): coordinate transformation, from ecliptic to equator or vice-versa

[]{#Hlk478111295}

```
/* equator -> ecliptic : eps must be positive
* ecliptic -> equator : eps must be negative
* eps, longitude and latitude are in positive degrees! */
void swe_cotrans(
  double *xpo, /* 3 doubles: long., lat., dist. to be converted; distance remains unchanged, can be set to 1.00 */
  double *xpn, /* 3 doubles: long., lat., dist. Result of the conversion */
  double eps); /* obliquity of ecliptic, in degrees. */
```

### 18.6.2 swe_cotrans_sp(): coordinate transformation of position and speed, from ecliptic to equator or vice-versa

[]{#Hlk478111388}

```
/ * equator -> ecliptic : eps must be positive
* ecliptic -> equator : eps must be negative
* eps, long., lat., and speeds in long. and lat. are in degrees! */
void swe_cotrans_sp(
  double *xpo, /* 6 doubles, input: long., lat., dist. and speeds in long., lat and dist. */
  double *xpn, /* 6 doubles, position and speed in new coordinate system */
  double eps); /* obliquity of ecliptic, in degrees. */
```

### 18.6.3 swe_get_planet_name(): get the name of a planet

```
char* swe_get_planet_name(
  int ipl, /* planet number */
  char* plan_name); /* address for planet name, at least 20 char */
```

### 18.6.4 swe_degnorm(): normalize degrees to the range 0 \... 360

[]{#Hlk478111399}

```
double swe_degnorm(double x);
```

### 18.6.5 swe_radnorm(): normalize radians to the range 0 \... 2 PI

```
double swe_radnorm(double x);
```

### 18.6.6 swe_deg_midp(), swe_rad_midp(): midpoint of two angles

The midpoint of the shorter arc between `x0` and `x1`, in degrees
normalized to 0 \... 360, or in radians normalized to 0 \... 2 PI. For
opposite points the result is `x0` - 90 degrees.

```
double swe_deg_midp(double x1, double x0);
double swe_rad_midp(double x1, double x0);
```

### 18.6.7 swe_difrad2n(): distance in radians

`p1` - `p2` in radians, normalized to -PI \... PI (-PI included, PI
excluded); the radian version of [swe_difdeg2n()]{.fn}.

```
double swe_difrad2n(double p1, double p2);
```

### 18.6.8 swe_split_deg(): split degrees to sign/nakshatra, degrees, minutes, seconds of arc

This function takes a decimal degree number as input and provides sign
or nakshatra, degree, minutes, seconds and fraction of second. It can
also round to seconds, minutes, degrees. For more details see the
specifications below.

```
double swe_split_deg(
  double ddeg,
  int32 roundflag,
  int32 *ideg,
  int32 *imin,
  int32 *isec,
  double *dsecfr,
  int32 *isgn);
/* splitting decimal degrees into (zod. sign,) deg, min, sec. *
* input:
* ddeg decimal degrees, ecliptic longitude
* roundflag by default there is no rounding. if rounding is
* required, the following bits can be set:
# define SE_SPLIT_DEG_ROUND_SEC 1
# define SE_SPLIT_DEG_ROUND_MIN 2
# define SE_SPLIT_DEG_ROUND_DEG 4
# define SE_SPLIT_DEG_ZODIACAL 8 * split into zodiac signs
# define SE_SPLIT_DEG_NAKSHATRA 1024 * split into nakshatras *
# define SE_SPLIT_DEG_KEEP_SIGN 16 * don't round to next zodiac sign/nakshatra,
* e.g. 29.9999998 will be rounded
* to 29°59'59" (or 29°59' or 29°)
* or next nakshatra:
* e.g. 13.3333332 will be rounded
* to 13°19'59" (or 13°19' or 13°)
# define SE_SPLIT_DEG_KEEP_DEG 32 * don't round to next degree
* e.g. 10.9999999 will be rounded
* to 10d59'59" (or 10d59' or 10d)
* output:
* ideg degrees,
* imin minutes,
* isec seconds,
* dsecfr fraction of seconds
* isgn zodiac sign number;
* or +/- sign
```

## 18.7 Other functions that may be useful

Functions for calculations in centiseconds are no longer used in the
Swiss Ephemeris, but still available. A centisecond is 100th of an arc
second. The C type CSEC or centisec is a 32-bit integer.

### 18.7.1 Normalize argument into interval \[0..DEG360\]

[]{#Hlk478111710}

```
centisec swe_csnorm(centisec p);
```

### 18.7.2 Distance in centisecs p1 - p2 normalized to \[0..360\]

[]{#Hlk478111870}

```
centisec swe_difcsn(centisec p1, centisec p2);
```

### 18.7.3 Distance in degrees

[]{#Hlk478111884}

```
double swe_difdegn(double p1, double p2);
```

### 18.7.4 Distance in centisecs p1 - p2 normalized to \[-180..180\]

[]{#Hlk478111918}

```
centisec swe_difcs2n(centisec p1, centisec p2);
```

### 18.7.5 Distance in degrees

[]{#Hlk478111928}

```
double swe_difdeg2n(double p1, double p2);
```

### 18.7.6 Round second, but at 29.5959 always down

[]{#Hlk478111937}

```
centisec swe_csroundsec(centisec x);
```

### 18.7.7 Double to long with rounding, no overflow check

[]{#Hlk478111943}

```
long swe_d2l(double x);
```

### 18.7.8 Day of week

[]{#Hlk478111951}

```
/* Monday = 0, ... Sunday = 6, former function name: day_of_week() */
int swe_day_of_week(double jd);
```

### 18.7.9 Centiseconds -\> time string

[]{#Hlk478112061}

```
/* former function name: TimeString() */
char * swe_cs2timestr(CSEC t, int sep, AS_BOOL suppressZero, char *a);
```

### 18.7.10 Centiseconds -\> longitude or latitude string

[]{#Hlk478112074}

```
/* former function name: LonLatString() */
char * swe_cs2lonlatstr(CSEC t, char pchar, char mchar, char *s);
```

### 18.7.11 Centiseconds -\> degrees string

[]{#Hlk478112081}

```
/* former function name: DegreeString() */
char * swe_cs2degstr(CSEC t, char *a);
```

## 18.8 Contexts (since 3.01.00)

```
swe_ctx *swe_ctx_new(void);
void swe_ctx_free(swe_ctx *ctx);
void swe_ctx_close(swe_ctx *ctx);
```

Every function of 18.1 to 18.7 that uses the state of the library has a
context version swe_ctx_X(ctx, ...) with the context as first parameter,
see 20.2.

# 19 The SWISSEPH DLLs

The folder windows of the SE 3 repository
<https://github.com/aloistr/swisseph3/tree/main/windows> contains the
DLLs swedll32.dll (32 bit) and swedll64.dll (64 bit) with their import
libraries swedll32.lib and swedll64.lib, and in folder vb the
declarations of the DLL functions for Visual Basic and VBA. The DLLs
have the same names and export the functions of the DLLs of SE 2.10.04
and, since 3.01.00, the context functions (chapter 20). The functions use the calling convention \_\_stdcall; the
32-bit DLL exports decorated names (e.g. \_swe_calc@24), as required by
VBA. The ephemeris for 1200 CE to 2400 CE is built into the DLLs. Like
the DLLs of release 2.10.04, they are built with clang-cl (the clang
compiler with the command-line options of Microsoft's compiler) and
lld-link (the LLVM linker); see windows/readme.md.

Since release 3.00.01 the DLLs keep the data of the library per thread
(thread-local storage), as the library does on Linux and macOS: several
threads can compute at the same time. Settings such as
[swe_set_ephe_path()]{.fn}, [swe_set_topo()]{.fn} or
[swe_set_sid_mode()]{.fn} apply only to the thread that calls them; each
thread must make its own settings. The DLLs of 3.00.00 shared these data
between all threads, and calculations in parallel threads could crash.

# 20 Contexts: several independent states (since 3.01.00)

**What the state is.** Between two calls, the Swiss Ephemeris keeps data
that later calls use. Together these data are called the state of the
library:

-   the settings: ephemeris path and JPL file ([swe_set_ephe_path()]{.fn},
    [swe_set_jpl_file()]{.fn}), geographic position of the observer
    ([swe_set_topo()]{.fn}), sidereal mode ([swe_set_sid_mode()]{.fn}),
    tidal acceleration, Delta T set by the user, astronomical models,
    interpolation of the nutation, lapse rate;
-   the open ephemeris files and the data read from them;
-   results that the next call can reuse, e.g. the positions of the Earth
    and the Sun for the same date.

**One state per thread.** Every thread of a program has its own state; it
is created at the first call of the thread (thread-local storage, chapter
19). Several threads can therefore compute at the same time, each with its
own settings. This is how the functions swe_X() of chapters 2 to 17 work,
as in 3.00.01: **existing programs need no change.**

**Further states: contexts.** Since 3.01.00 a program can create further
states, called contexts, with [swe_ctx_new()]{.fn}, and pass one of them to
the functions swe_ctx_X(). Each context has its own settings, files and
saved results, independent of the other contexts and of the states of the
threads. Contexts help in two cases:

-   One thread computes with several settings in turn, e.g. a server that
    computes for several observers or sidereal modes. Without contexts it
    must set the settings again before every calculation; with one context
    per setting it does not.
-   The state must not be bound to a thread, e.g. in a thread pool where
    a job may run in different threads, or in a language binding whose
    objects each have their own settings.

| | Functions swe_X() | Functions swe_ctx_X() (contexts) |
|--------------|-------------------------------|-------------------------------|
| State | one per thread, created at its first call | one per context: [swe_ctx_new()]{.fn} creates it, [swe_ctx_free()]{.fn} ends it |
| Threads | thread-safe; settings apply only to the calling thread | thread-safe if no context is used by two threads at the same time |
| Several settings in one thread | no: set them again before every calculation | yes: one context per setting |

Every function swe_X() that uses the state has a context version
swe_ctx_X() with the context as first parameter; the other parameters and
the results are those of swe_X():

```
swe_ctx *ctx = swe_ctx_new();
swe_ctx_set_ephe_path(ctx, NULL);
swe_ctx_set_sid_mode(ctx, SE_SIDM_LAHIRI, 0, 0);
iflgret = swe_ctx_calc_ut(ctx, tjd_ut, SE_MOON, SEFLG_SPEED | SEFLG_SIDEREAL, xx, serr);
swe_ctx_free(ctx);
```

## 20.1 swe_ctx_new(), swe_ctx_free(), swe_ctx_close()

```
/* a new context; NULL if there is not enough memory */
swe_ctx *swe_ctx_new(void);
/* end of a context: closes its files as swe_close() and frees it */
void swe_ctx_free(swe_ctx *ctx);
/* closes the files of the context and frees its memory as swe_close();
 * the context remains usable, swe_ctx_free() frees it */
void swe_ctx_close(swe_ctx *ctx);
```

A new context has the settings that a new thread has; as there, set the
ephemeris path ([swe_ctx_set_ephe_path()]{.fn}, see 2.2) or the JPL file
first. `swe_ctx` is an incomplete type: programs use only pointers to it.
`swe_ctx_free(NULL)` does nothing. After [swe_ctx_close()]{.fn}, call
[swe_ctx_set_ephe_path()]{.fn} again before further calculations with the
context, as after [swe_close()]{.fn} (2.3).

## 20.2 Functions with and without context

The 79 context versions are declared in [swephexp.h]{.file}, at the end of
the exported functions and in the order of the functions swe_X(); the DLLs
(chapter 19) export them with the calling convention \_\_stdcall, the
32-bit DLL with decorated names (e.g. \_swe_ctx_calc@28), and
[swedll.h]{.file} declares them.

These 28 functions use no state; they have no context version and are
called as before: [swe_julday()]{.fn}, [swe_revjul()]{.fn},
[swe_date_conversion()]{.fn}, [swe_utc_time_zone()]{.fn},
[swe_day_of_week()]{.fn}, [swe_degnorm()]{.fn}, [swe_radnorm()]{.fn},
[swe_deg_midp()]{.fn}, [swe_rad_midp()]{.fn}, [swe_difdegn()]{.fn},
[swe_difdeg2n()]{.fn}, [swe_difrad2n()]{.fn}, [swe_csnorm()]{.fn},
[swe_difcsn()]{.fn}, [swe_difcs2n()]{.fn}, [swe_csroundsec()]{.fn},
[swe_d2l()]{.fn}, [swe_cs2timestr()]{.fn}, [swe_cs2lonlatstr()]{.fn},
[swe_cs2degstr()]{.fn}, [swe_cotrans()]{.fn}, [swe_cotrans_sp()]{.fn},
[swe_refrac()]{.fn}, [swe_refrac_extended()]{.fn},
[swe_house_name()]{.fn}, [swe_get_ayanamsa_name()]{.fn},
[swe_version()]{.fn}, [swe_get_library_path()]{.fn}.

## 20.3 Rules

**Independence.** A context is independent of all other contexts and of
the default states of the threads: the settings, files and positions of
one never change the results of another. A program may use swe_X() and
swe_ctx_X() side by side.

**Threads.** A context must not be used by two threads at the same time.
It may be created in one thread and used in another; if several threads
use it one after the other, the program must synchronize them. For
parallel calculations every thread uses its own context or its own default
state.

**Memory and files.** Every context opens its own files and keeps its own
data. Measured on Linux x86-64: a new context needs 34464 bytes; the
planets Sun to Pluto from the Swiss Ephemeris files add 17 KB and one open
file, the fixed stars 0.4 MB and one file, a JPL file (de441.eph) 0.6 MB
and one file. [swe_ctx_free()]{.fn} closes the files and frees all of it.

**Speed.** A function swe_ctx_X() is as fast as swe_X(): 20000 dates with
Sun to Pluto, mean node and Chiron with speed, the topocentric Moon and
Placidus houses took 1.90 s with both (gcc -O2, Linux x86-64).

## 20.4 Example: swectx.c

The program [swectx.c]{.file} of the source code distribution (chapter 23;
Linux: make swectx) computes the Moon for an observer in Zurich (tropical)
and one in Delhi (sidereal, Lahiri), each with its own context:

```
#include <stdio.h>
#include "swephexp.h"
int main(void)
{
  double tjd_ut, xz[6], xd[6];
  char serr[AS_MAXCH];
  int day;
  swe_ctx *zurich = swe_ctx_new();
  swe_ctx *delhi = swe_ctx_new();
  if (zurich == NULL || delhi == NULL)
    return 1;
  swe_ctx_set_ephe_path(zurich, NULL);
  swe_ctx_set_topo(zurich, 8.55, 47.37, 400);
  swe_ctx_set_ephe_path(delhi, NULL);
  swe_ctx_set_topo(delhi, 77.21, 28.61, 216);
  swe_ctx_set_sid_mode(delhi, SE_SIDM_LAHIRI, 0, 0);
  for (day = 1; day <= 3; day++) {
    tjd_ut = swe_julday(2027, 1, day, 0, SE_GREG_CAL);
    if (swe_ctx_calc_ut(zurich, tjd_ut, SE_MOON, SEFLG_SPEED | SEFLG_TOPOCTR, xz, serr) < 0)
      printf("error: %s\n", serr);
    if (swe_ctx_calc_ut(delhi, tjd_ut, SE_MOON, SEFLG_SPEED | SEFLG_TOPOCTR | SEFLG_SIDEREAL, xd, serr) < 0)
      printf("error: %s\n", serr);
    printf("%d Jan 2027: Zurich %11.7f, Delhi %11.7f\n", day, xz[0], xd[0]);
  }
  swe_ctx_free(zurich);
  swe_ctx_free(delhi);
  return 0;
}
```

Output (the same as swetest -topo and -sid1):

```
1 Jan 2027: Zurich 205.4468648, Delhi 180.9149433
2 Jan 2027: Zurich 217.9042899, Delhi 193.5460935
3 Jan 2027: Zurich 230.1038424, Delhi 205.9158205
```

# 21 Using the Swiss Ephemeris with Perl

The Perl module SwissEph gives access to all functions and constants of
the Swiss Ephemeris that are exported in [swephexp.h]{.file}. It is on
GitHub: <https://github.com/aloistr/perl-sweph>. The module calls the
Swiss Ephemeris C library through XSUB ("eXternal SUBroutine"); it is
linked either with the shared library libswe.so or statically with
libswe.a, both built from the source code of Swiss Ephemeris 3
(<https://github.com/aloistr/swisseph3>, make libswe or make libswe.a).
The README of the module describes the installation; the documentation
is in lib/SwissEph.pm (perldoc lib/SwissEph.pm). The version number of
the module is that of the Swiss Ephemeris release for which it was made.

# 22 The C sample program for Windows (chapter removed)

See chapter 19 "The SWISSEPH DLLs".

# 23 The source code distribution

The Swiss Ephemeris source code, documentation and the compressed
ephemeris files are maintained in the public GitHub repositories
<https://github.com/aloistr/swisseph> (Swiss Ephemeris version 2) and
<https://github.com/aloistr/swisseph3> (Swiss Ephemeris version 3).

The readme file in the repository is the authoritative and most
up-to-date description of what can be downloaded and from where. This
chapter only gives an overview.

**Contents of the source distribution**

The core of the library consists of

sweph.c, swephlib.c, swemplan.c, swemmoon.c, swejpl.c, swedate.c,
swehouse.c, swecl.c, swehel.c, sepl_12.c and sepl_18.c (the latter two
with SE 3 only), and since 3.02 swecross.c, swefixstar.c, swesid.c,
swefile.c and sweapp.c (parts of the former sweph.c), sefstars_dat.c and
seorbel_dat.c (the built-in data of sefstars.txt and seorbel.txt, written
by the program mkbuiltin.c with the parsers of the library; make builtin),

with their header files.

The public interface is declared in [swephexp.h]{.file}; include only this file
in your own programs.

The programs [swetest.c]{.file}, [swevents.c]{.file} (with [swevents.h]{.file}),
[swemini.c]{.file} and [swectx.c]{.file} are examples and test tools and are
not part of the library.

The program [swetest.c]{.file} is the Swiss Ephemeris command-line test and
demonstration program, and it is also widely used as a practical tool.
From the command line it computes planetary, lunar, asteroid and
fixed-star positions, house cusps, and sidereal time for given dates, in
many coordinate systems and with many options. It can also find solar
and lunar eclipses, occultations, planetary crossings and heliacal
events, and print the results as tables. Developers use it to check
their own programs' output against the library, and as a source of
examples of how the swe\_\* functions are called.

The program [swemini.c]{.file} is a minimal C program that exemplifies how to
calculate planetary positions.

The program [swectx.c]{.file} (since 3.01.00) is the example of chapter
20.4: two contexts with different observers and sidereal modes.

The program swevents.c finds astronomical events for the planets over a
date range, e.g., conjunctions and oppositions with the Sun, retrograde
and direct stations, sign ingresses, perihelion and aphelion, and node
crossings.

A makefile for Unix-like systems is included. The folder doc contains
this documentation, setest contains test suites, bin contains swetest
for Linux, and windows contains the files for Windows. Third-party code
that uses the Swiss Ephemeris is in the folder contrib of the SE 2
repository (<https://github.com/aloistr/swisseph/tree/master/contrib>).

**Windows**

The folder windows contains the DLLs (see chapter 19), the programs
swetest.exe and swevents.exe (64 bit), the sample program swewin32.exe
(32 bit) with its source code, and declarations of the DLL functions for
Visual Basic and VBA.

**Ephemeris data files**

The compressed planet, moon and main-asteroid files (files sepl\*.se1,
semo\*.se1, seas\*.se1 with SE 2; unified files sepl\*.se3 with SE
version 3) are in the repository folder ephe.

Since SE versions 2.10.04 and 3.00.00, these files have been generated
from JPL DE441; they can also be used with older versions of SE 2.

Files for individual numbered asteroids are organized in folders ast0,
ast1, \... astN \..., where N is the asteroid number divided by 1000;
short files (`*s`.se1) cover 1500 to 2100 CE, long files (\*.se1, only
for named asteroids) cover 3000 BCE to 3000 CE.

**License**

The Swiss Ephemeris is dual-licensed (AGPL or Swiss Ephemeris
Professional License). See LICENSE.TXT and
<https://www.astro.com/swisseph>.

**Other languages**

Astrodienst maintains bindings of Swiss Ephemeris 3 for Python
(pyswisseph3), Perl (perl-sweph, module SwissEph, chapter 21), Node.js
(swisseph3) and WebAssembly with a JavaScript API (swe3wasm). Bindings for
Rust, Swift and Dart will follow soon.

Interfaces by others for further languages (Java, PHP, C#, Delphi, VBA) are
listed in the file readme.md of the folder contrib of the SE 2 repository
(see above). They are not maintained by Astrodienst.

# 24 The PLACALC compatibility API (chapter removed)

(Chapter has been removed.)

# 25 Documentation files

All documentation is in the Github repository

# 26 Swisseph with different hardware and compilers (chapter removed)

(Chapter has been removed.)

# 27 Debugging and Tracing Swisseph

SE 3 does not support the tracing functionality any longer.

# 28 Updates

## 28.1 Updates of documentation

| Updated | By | Change |
|-----------|------------|------------------------------------------------------------|
| 30-sep-1997 | Alois | added chapter 10 (sample programs) |
| 7-oct-1997 | Dieter | inserted chapter 7 (house calculation) |
| 8-oct-1997 | Dieter | appendix "Changes from version 1.00 to 1.01" |
| 12-oct-1997 | Alois | added new chapter 10 Using the DLL with Visual Basic |
| 26-oct-1997 | Alois | improved implementation and documentation of [swe_fixstar()]{.fn} |
| 28-oct-1997 | Dieter | changes from Version 1.02 to 1.03 |
| 29-oct-1997 | Alois | added VB sample extension, fixed VB declaration errors |
| 9-nov-1997 | Alois | added Delphi declaration sample |
| 8-dec-1997 | Dieter | remarks concerning computation of asteroids, changes to version 1.04 |
| 8-jan-1998 | Dieter | changes from version 1.04 to 1.10. |
| 12-jan-1998 | Dieter | changes from version 1.10 to 1.11. |
| 21-jan-1998 | Dieter | calculation of topocentric planets and house positions (1.20) |
| 28-jan-1998 | Dieter | Delphi 1.0 sample and declarations for 16- and 32-bit Delphi (1.21) |
| 11-feb-1998 | Dieter | version 1.23 |
| 7-mar-1998 | Alois | version 1.24 support for Borland C++ Builder added |
| 4-jun-1998 | Alois | version 1.25 sample for Borland Delphi-2 added |
| 29-nov-1998 | Alois | version 1.26 source code information added §16, Placalc API added |
| 1-dec-1998 | Dieter | chapter 19 and some additions in beginning of Appendix. |
| 2-dec-1998 | Alois | equation of time explained (in §4), changes version 1.27 explained |
| 3-dec-1998 | Dieter | note on ephemerides of 1992 QB1 and 1996 TL66 |
| 17-dec-1998 | Alois | note on extended time range of 10\'800 years |
| 22-dec-1998 | Alois | appendix A |
| 12-jan-1999 | Dieter | eclipse functions added, version 1.31 |
| 19-apr-1999 | Dieter | version 1.4 |
| 8-jun-1999 | Dieter | chapter 21 on tracing an debugging Swisseph |
| 27-jul-1999 | Dieter | info about sidereal calculations |
| 16-aug-1999 | Dieter | version 1.51, minor bug fixes |
| 15-feb-2000 | Dieter | many things for version 1.60 |
| 19-mar-2000 | Vic Ogi | swephprg.doc re-edited |
| 17-apr-2002 | Dieter | documentation for version 1.64 |
| 26-jun-2002 | Dieter | version 1.64.01 |
| 31-dec-2002 | Alois | edited doc to remove references to 16-bit version |
| 12-jun-2003 | Alois/Dieter | documentation for version 1.65 |
| 10-jul-2003 | Dieter | documentation for version 1.66 |
| 25-may-2004 | Dieter | documentation of eclipse functions updated |
| 31-mar-2005 | Dieter | documentation for version 1.67 |
| 3-may-2005 | Dieter | documentation for version 1.67.01 |
| 22-feb-2006 | Dieter | documentation for version 1.70.00 |
| 2-may-2006 | Dieter | documentation for version 1.70.01 |
| 5-feb-2006 | Dieter | documentation for version 1.70.02 |
| 30-jun-2006 | Dieter | documentation for version 1.70.03 |
| 28-sep-2006 | Dieter | documentation for version 1.71 |
| 29-may-2008 | Dieter | documentation for version 1.73 |
| 18-jun-2008 | Dieter | documentation for version 1.74 |
| 27-aug-2008 | Dieter | documentation for version 1.75 |
| 7-apr-2009 | Dieter | documentation of version 1.76 |
| 3-sep-2013 | Dieter | documentation of version 1.80 |
| 10-sep-2013 | Dieter | documentation of version 1.80 corrected |
| 11-feb-2014 | Dieter | documentation of version 2.00 |
| 4-mar-2014 | Dieter | documentation of [swe_rise_trans()]{.fn} corrected |
| 18-mar-2015 | Dieter | documentation of version 2.01 |
| 11-aug-2015 | Dieter | documentation of version 2.02 |
| 14-aug-2015 | Dieter | documentation of version 2.02.01 |
| 16-oct-2015 | Dieter | documentation of version 2.03 |
| 21-oct-2015 | Dieter | documentation of version 2.04 |
| 27-may-2015 | Dieter | documentation of version 2.05 |
| 27-may-2015 | Dieter | documentation of version 2.05.01 |
| 10-jan-2016 | Dieter | documentation of version 2.06 |
| 5-jan-2018 | Dieter | documentation of version 2.07 |
| 1-feb-2018 | Dieter | documentation of version 2.07.01 |
| 22-feb-2018 | Dieter | docu of [swe_fixstar2()]{.fn} improved |
| 11-sep-2019 | Simon Hren | Reformatting of documentation |
| 22-jul-2020 | Dieter | Documentation of version 2.09 |
| 23-jul-2020 | Dieter | Documentation of version 2.09.01 |
| 27-jul-2020 | Dieter | Small corrections |
| 18-aug-2020 | Dieter | Documentation of version 2.09.02 |
| 1-sep-2020 | Dieter | Documentation of version 2.09.03s |
| 1-dec-2020 | Dieter | Documentation of version 2.10 |
| 9-dec-2020 | Dieter | Dieter: "AD" replaced by "CE" and "BC" replaced by "BCE". |
| 15-dec-2020 | Alois | Minor cosmetics |
| 27-jan-2021 | Dieter | Small additions and minor cosmetics based on proposals by Aum Hren |
| 2-may-2021 | Dieter | Release notes for version 2.10.01 |
| 4-aug-2021 | Alois | Release notes for version 2.10.02 |
| 27-aug-2022 | Alois | Release notes for version 2.10.03 |
| 25-oct-2026 | Dieter | Release notes for versions 2.10.04 and 3.00 |
| 9-dec-2026 | Alois | Release notes for version 3.00.01 |
| 13-dec-2026 | Alois | Release notes for version 3.01.00; chapter 20 Contexts |
| 15-dec-2026 | Alois | Release notes for version 3.01.01; 2.2 and 6.2: a new star file needs [swe_close()]{.fn} |
| 17-dec-2026 | Alois | Release notes for version 3.02.00; chapter 23 source files |

## 28.2 Release History

| Release | Date | Changes |
|-------|-----------|------------------------------------------------------------|
| 1.00 | 30-sep-1997 |  |
| 1.01 | 9-oct-1997 | [houses()]{.fn}, sidtime() made more convenient for developer, Vertex added. |
| 1.02 | 16-oct-1997 | [houses()]{.fn} changed again, Visual Basic support, new numbers for fictitious planets This release was pushed to all existing licensees at this date. |
| 1.03 | 28-oct-1997 | minor bug fixes, improved [swe_fixstar()]{.fn} functionality. This release was not pushed, as the changes and bug fixes are minor; no changes of function definitions occurred. |
| 1.04 | 8-dec-1997 | minor bug fixes; more asteroids. |
| 1.10 | 9-jan-1998 | bug fix, s. Appendix. This release was pushed to all existing licensees at this date. |
| 1.11 | 12-jan-1998 | small improvements |
| 1.20 | 20-jan-1998 | **new**: topocentric planets and house positions; a minor bug fix |
| 1.21 | 28-jan-1998 | Delphi declarations and sample for Delphi 1.0 |
| 1.22 | 2-feb-1998 | asteroids moved to subdirectory. [Swe_calc()]{.fn} finds them there. |
| 1.23 | 11-feb-1998 | two minor bug fixes. |
| 1.24 | 7-mar-1998 | documentation for Borland C++ Builder added, see section 14.3 |
| 1.25 | 4-jun-1998 | sample for Borland Delphi-2 added |
| 1.26 | 29-nov-1998 | full source code made available, Placalc API documented |
| 1.27 | 2-dec-1998 | changes to `SE_EPHE_PATH` and [swe_set_ephe_path()]{.fn} |
| 1.30 | 17-dec-1998 | time range extended to 10\'800 years |
| 1.31 | 12-jan-1999 | **new**: Eclipse functions added |
| 1.40 | 19-apr-1999 | **new**: planetary phenomena added; bug fix in swe_sol_ecl_when_glob(); |
| 1.50 | 27-jul-1999 | **new**: SIDEREAL planetary positions and houses; new fixstars.cat |
| 1.51 | 16-aug-1999 | minor bug fixes |
| 1.60 | 15-feb-2000 | major release with many new features and some minor bug fixes |
| 1.61 | 11-sep-2000 | minor release, additions to se_rise_trans(), [swe_houses()]{.fn}, fictitious planets |
| 1.61.01 | 18-sep-2000 | minor release, added Alcabitus house system |
| 1.61.02 | 10-jul-2001 | minor release, fixed bug which prevented asteroid files \> 22767 to be accepted |
| 1.61.03 | 20-jul-2001 | minor release, fixed bug which was introduced in 1.61.02: Ecliptic was computed in Radians instead of degrees |
| 1.62.00 | 23-jul-2001 | minor release, several bug fixes, code for fictitious satellites of the Earth, asteroid files \> 55535 are accepted |
| 1.62.01 | 16-oct-2001 | bug fix, string overflow in sweph.c::read_const(), |
| 1.63.00 | 5-jan-2002 | added house calculation to [swetest.c]{.file} and [swetest.exe]{.file} |
| 1.64.00 | 6-mar-2002 | house system 'G' for house functions and function [swe_gauquelin_sector()]{.fn} for Gauquelin sector calculations  occultations of planets and fixed stars by the moon  new Delta T algorithms |
| 1.64.01 | 26-jun-2002 | bug fix in [swe_fixstar()]{.fn}. Stars with decl. between --1° and 0° were wrong |
| 1.65.00 | 12-jun-2003 | long variables replaced by INT32 for 64-bit compilers |
| 1.66.00 | 10-jul-2003 | house system 'M' for Morinus houses |
| 1.67.00 | 31-mar-2005 | update Delta T |
| 1.67.01 | 3-may-2005 | docs for sidereal calculations (Chap. 10) updated (precession-corrected transits) |
| 1.70.00 | 22-feb-2006 | all relevant IAU resolutions up to 2005 have been implemented |
| 1.70.01 | 2-may-2006 | minor bug fix |
| 1.70.02 | 5-may-2006 | minor bug fix |
| 1.70.03 | 30-jun-2006 | bug fix |
| 1.71 | 28-sep-2006 | Swiss Ephemeris functions able to calculate minor planet no 134340 Pluto |
| 1.72 | 28-sep-2007 | new function [swe_refrac_extended()]{.fn}, Delta T update, minor bug fixes |
| 1.73 | 29-may-2008 | new function swe_fixstars_mag(), Whole Sign houses |
| 1.74 | 18-jun-2008 | bug fixes |
| 1.75 | 27-aug-2008 | Swiss Ephemeris can read newer JPL ephemeris files; bug fixes |
| 1.76 | 7-apr-2009 | heliacal risings, UTC and minor improvements/bug fixes |
| 1.77 | 26-jan-2010 | [swe_deltat()]{.fn}, [swe_fixstar()]{.fn} improved, swe_utc_time_zone added |
| 1.78 | 3-aug-2012 | new precession, improvement of some eclipse functions, some minor bug fixes |
| 1.79 | 18-apr-2013 | new precession, improvement of some eclipse functions, some minor bug fixes |
| 1.80 | 3-sep-2013 | security update, APC houses, bug fixes |
| 2.00 | 11-feb-2014 | Swiss Ephemeris is now based on JPL Ephemeris DE431 |
| 2.01 | 18-mar-2015 | udates for tidal acceleration of the Moon with DE431, Delta T, and leap seconds.  a number of bug fixes |
| 2.02 | 11-aug-2015 | new functions [swe_deltat_ex()]{.fn} and swe_get_ayanamsha_ex()/swe_get_ayanamsha_ex_ut()  a number of bug fixes |
| 2.02.01 | 14-aug-2015 | small corrections to new code, for better backward compatibility |
| 2.03 | 16-oct-2015 | Swiss Ephemeris thread-safe (except DLL) |
| 2.04 | 21-oct-2015 | Swiss Ephemeris DLL based on calling convention \_\_stdcall again, as used to be |
| 2.05 | 27-may-2015 | bug fixes, new ayanamshas, new house methods, osculating elements |
| 2.05.01 | 27-may-2015 | bug fix in new function [swe_orbit_max_min_true_distance()]{.fn} |
| 2.06 | 10-jan-2017 | new Delta T calculation |
| 2.07 | 10-jan-2018 | better performance of [swe_fixstar()]{.fn} and [swe_rise_trans()]{.fn} |
| 2.07.01 | 1-feb-2018 | compatibility with Microsoft Visual Studio, minor bugfixes (fixed star functions, leap seconds). |
| 2.08 | 13-jun-2019 | new Delta T and a number of minor bugfixes. |
| 2.09 | 23-jul-2020 | improved Placidus houses, sidereal ephemerides, planetary magnitudes; minor bug fixes. |
| 2.09.01 | 23-jul-2020 | bug fix for improved Placidus houses. |
| 2.09.02 | 18-aug-2020 | new functions [swe_houses_ex2()]{.fn}, swepeeds of house cusps. |
| 2.09.03 | 1-sep-2020 | minor bug fixes. |
| 2.10 | 3-dec-2020 | center of body, planetary moons, and planetocentric ephemerides |
| 2.10.01 | 5-may-2021 | Minor bug fixes and DE441 added to the list of usable JPL ephemerides |
| 2.10.02 | 4-aug-2021 | Added new functions swe_solcross etc, see chapter 5 |
| 2.10.03 | 27-aug-2022 | Improved Moon magnitude, bug fix in swe_lun_eclipse_when |
| 2.10.04 | 18-oct-2026 | SE 2.10.4, Swiss Ephemeris now fully based on DE441 |
| 3.00 | 4-dec-2026 | SE 3.00, Swiss Ephemeris now fully based on DE441 |
| 3.00.01 | 9-dec-2026 | bug fixes, thread-local storage in the Windows DLLs, faster calculation with speed |
| 3.01.00 | 13-dec-2026 | contexts: several independent states of the library (chapter 20); bug fixes |
| 3.01.01 | 15-dec-2026 | bug fixes: heliacal events, apparent Moon, fixed stars, built-in ephemeris |
| 3.02.00 | 17-dec-2026 | source code restructured (new source files, chapter 23); built-in fixed stars and fictitious bodies; heliacal events with swe_rise_trans(); bug fixes |

## 28.3 Changes from version 3.01.00 to version 3.02.00

The source code of the library was restructured, for code that is easier
to read and to maintain. The programming interface is unchanged and binary
compatible (libswe.so.1, the same DLL exports), the ephemeris files are
unchanged. Almost all of the work gives exactly the same numbers as
3.01.00; the changes of results are listed in (b) to (e). Release 3.02.00 contains all fixes of
3.01.01 (28.4); (c) and (k) describe them as changes from 3.01.00.

**(a)** Source files: [sweph.c]{.file} is split into topic files,
[swecross.c]{.file} (crossings of Sun, Moon and planets, chapter 4),
[swefixstar.c]{.file} (fixed stars), [swesid.c]{.file} (ayanamsa and
sidereal positions), [swefile.c]{.file} (ephemeris files) and
[sweapp.c]{.file} (apparent positions); the equation of time and the
conversion LMT/LAT moved to [swedate.c]{.file}. The makefile and
windows/build.sh list the new files; a program or language binding that
builds the library from its own list of source files must add them
(chapter 23). Very long functions are split into smaller ones, and
duplicated code is merged. The new folder utest contains unit tests of
internal functions (make utest), besides the test suite setest.

Built-in data of [sefstars.txt]{.file} and [seorbel.txt]{.file}
([sefstars_dat.c]{.file}, [seorbel_dat.c]{.file}: the records parsed into C
constants by the new program [mkbuiltin.c]{.file} with the parsers of the
library, make builtin; no file reading): the fixed stars and all fictitious bodies of
[seorbel.txt]{.file} (e.g. Planet_9) work without data files (3.2.3, 6.2). The two files
are now in the folder ephe/optional of the distribution, not in ephe: a
file in the ephemeris path is needed only to change data, and it has
priority; the files are searched
once, until [swe_close()]{.fn} or [swe_set_ephe_path()]{.fn}, and
[seorbel.txt]{.file} is read once instead of on every call.
[swe_get_current_file_data()]{.fn} with ifno = 4 returns "sefstars.txt" for the
built-in data. The compile switch `SE3_NOBUILTIN` leaves them out, as the
built-in planet files.

**(b)** Heliacal events, [swe_heliacal_ut()]{.fn} and
[swe_heliacal_pheno_ut()]{.fn} (8.17, 8.19): risings and settings are
computed with [swe_rise_trans()]{.fn}, with the refraction from the
atmospheric data `datm` and with apparent positions. Until 3.01, planets
below 63 deg latitude used a simplified method (fixed refraction 34.5',
no nutation, true positions), which also failed for the Moon at high
latitudes (errors up to hours). The times change by a median of 0.3 s
(start and end of visibility) and 5 to 16 s (optimum time, at most 98 s);
of 6496 events tested (Mercury to Saturn and the Moon, latitudes 0 to 62
deg, 2000 to 2050), 20 at the threshold of visibility change by one day.
The calculation is slower by about 12 % (Venus) and 2 % (Moon).

**(c)** Heliacal events, [swe_heliacal_ut()]{.fn} (8.17): the conjunction with
the Sun, from which the search for an event starts, was found by an
iteration that could end up to weeks away from the conjunction, near the
stations of Mercury. Evening lasts of Mercury were then days to weeks too
early or were missed, e.g. Sao Paulo (46.633 W, 23.55 S), start 1 Sep
2015: 3 Sep instead of 20 Sep 2015; start 13 Sep 1962: 8 Jan 1963 instead
of 26 Sep 1962. Now the conjunction is found by a search for the change
of sign of the longitude difference and bisection. Of 158040 searches
tested (Mercury and Venus all event types, Mars, Jupiter, Saturn, Moon; 5
places; start dates 1900 to 2100), 894 change, all evening lasts of
Mercury; all others are equal within 1 s. The calculation is 4 to 7 %
slower. This fix is also in release 3.01.01 (28.4). Reported on the mailing
list. On the Moon path of the function, two error buffers were read
before anything was written into them; they are now initialised.

**(d)** Sidereal houses with `SE_SIDBIT_ECL_T0` or `SE_SIDBIT_SSY_PLANE`
(12, 15.4), also with `SE_SIDM_J2000`, `SE_SIDM_J1900`, `SE_SIDM_B1950`
and `SE_SIDM_GALALIGN_MARDYKS`, which use `SE_SIDBIT_ECL_T0`: whole sign
houses ('W') start at sidereal sign boundaries, as in the other sidereal
modes (until 3.01 e.g. 155.78 deg instead of 150 deg, Lahiri, 1 Jan 2026,
Zurich); 'n' is the same as 'N'; `ascmc[8]` is 0, as described in 15.4.

**(e)** [swe_house_pos()]{.fn} for the house systems A, E and O (16):
differences in the last digit (at most 4.4e-15 houses), because the MC is
now computed with the same function as in [swe_houses()]{.fn}.

**(f)** [swe_sol_eclipse_when_glob()]{.fn} and
[swe_lun_occult_when_glob()]{.fn} (8.3, 8.7): eclipse types that cannot
occur return an error at once; until 3.01 they searched to the end of the
ephemeris (up to a minute or more). This concerns `SE_ECL_PENUMBRAL`,
annular and partial occultations of fixed stars, and central partial
eclipses combined with further type bits. A fixed star, given by
`starname`, is a point source: the annular and the partial types alone
give an error, combined with other types they are ignored (until 3.01 the
search for partial occultations of Regulus took about 40 s and found an
event in the year 8405).

**(g)** [swe_fixstar2()]{.fn} and [swe_fixstar2_mag()]{.fn} (6.2, 6.3): with
a damaged star file, every call lost about 150 KB of memory. If the star
file is missing or damaged and a star is not found, the error message
gives this reason instead of "could not find star name". The built-in
stars are found without a star file, as before.

**(h)** Memory accesses found by the unit tests and valgrind, without
effect on the results: `swi_icrs2fk5()` without `SEFLG_SPEED` copied
undefined speed values; the house system T within the polar circle read
cusps not yet computed; [swe_lun_eclipse_how()]{.fn} wrote into the array
`geopos` of the caller (a crash if that array is read-only).

**(i)** swetest: with -solecl and -occult (global), the duration at the
place of maximum is computed for sea level (until 3.01 the height there
was undefined, and the duration could differ between builds, e.g. by
0.16 s); with -solecl and -lunecl and -clink, for longitudes from 100 deg
the longitude in the chart links was followed by the latitude (e.g.
134e200270s1530 instead of 134e2002).

**(j)** Iterations: after the error of (c), all iterations of the library
were reviewed. [swe_heliacal_ut()]{.fn} with `SE_HELFLAG_AVKIND_PTO` did not
return for a star that is circumpolar at the place of observation (e.g.
Capella at 47 N); it now returns "not found" (-2). When it found an
event, it returned a flag value (e.g. 36434) instead of OK; it now
returns OK. Limits of the number
of passes were added to the crossing functions ([swe_solcross()]{.fn},
[swe_mooncross()]{.fn}, [swe_mooncross_node()]{.fn},
[swe_helio_cross()]{.fn}), the new moon search of the heliacal functions,
the orbit distance functions and the Kepler equation; an asteroid file
with a name of blanks only no longer makes the library write outside a
buffer. Static checks (clang analyzer, sanitizers): an unknown nutation
model number in [swe_set_astro_models()]{.fn} gave positions without
nutation and an undefined value in [swe_sidtime()]{.fn} and
[swe_houses()]{.fn}; unknown numbers now select the default model. An
empty star file no longer passes a null pointer to `qsort()` and
`bsearch()`.
The heliacal functions wrote their default values into the arrays
`datm[]` and `dobs[]` of the caller; a program that reused the arrays
for another place kept the atmosphere of the first place (e.g. an evening
first of Venus 2 days off). The arrays are now left unchanged.

**(k)** Reports on the mailing list (all also in 3.01.00; fixed in 3.01.01,
except the limit of the iterations of the crossing functions): after
[swe_close()]{.fn} and a new star file, the fixed-star functions
([swe_fixstar()]{.fn}, [swe_fixstar2()]{.fn}, their _ut and _mag variants)
returned the data of the old file for the star of their last call, and
the heliacal functions kept its magnitude; [swe_close()]{.fn} now clears
these data. The heliacal functions also kept the name of a star whose
magnitude was not found, and the next call returned OK with magnitude 0;
they now return the error again. With the built-in ephemeris, a
successful call in the first day of a file (taken from the previous,
built-in file) left the message "SwissEph file 'sepl_12.se3' not found"
in `serr`; `serr` is now empty. The crossing functions of (j) did not
return for [swe_solcross()]{.fn} with `SEFLG_HELCTR`; they now return an
error (a time before the start date). Apparent Moon: at each segment
boundary of the Earth (EMB) in the ephemeris files the two segments
differ by some 10 m; during the light-time (1.3 s) after a boundary the
Earth at the time of observation and the Earth at the time of emission
were taken from different segments, and the apparent Moon had a step of
up to 47 mas (mostly 5 to 20 mas; at all 30033 boundaries of the files).
[swe_mooncross_ut()]{.fn} did not return for a longitude inside such a
step. In these 1.3 s the Earth at the time of emission is now computed
from the segment of the time of observation; the step is below 0.005
mas, and all other results are unchanged (bit-identical).

**(l)** Memory safety (a private report with 17 defects, found with
AddressSanitizer; none of them changes a result for valid input and
intact files). Valid input: `SEFLG_JPLHOR` without the EOP files
`eop_1962_today.txt` and `eop_finals.txt` crashed in
[swe_get_ayanamsa_ex()]{.fn} and [swe_gauquelin_sector()]{.fn} (e.g.
swetest -ay -sid1 -jplhor); the flag is now treated as in
[swe_calc()]{.fn}. [swe_rise_trans()]{.fn} for a star near a geographic
pole could write past an internal array. A long ephemeris path could
overflow `serr` by one byte. Values passed by the calling program: a huge
date (e.g. JD 1e300) overflowed message buffers for the mean node and
apogee, asteroids, Chiron, the JPL ephemeris, eclipses and
[swe_utc_to_jd()]{.fn} (seconds); such numbers are now written as
1.000000e+300. A NaN date crashed the mean node and apogee; it now
returns an error. An object name of more than 255 characters in
[swe_vis_limit_mag()]{.fn} overflowed the stack.
[swe_get_ayanamsa_name()]{.fn} with a negative mode, and
[swe_pheno()]{.fn} and [swe_rise_trans()]{.fn} with planet number -1,
read outside a table. Damaged data files: the readers of
`sefstars.txt`, `sedeltat.txt`, `seorbel.txt` (an endless loop), the EOP
files, the .se3/.se1 ephemeris files and the JPL files now check the
lengths, counts and numbers they read, and report a damaged file instead
of writing outside a buffer. New letters in the message "Ephemeris file
... is damaged": o (body number), p (number of coefficients), q (segment
dates). The ephemeris files of the test suite and the JPL files DE404,
DE406, DE430, DE431, DE440 and DE441 pass the new checks with unchanged
results. Changed behaviour: [swe_vis_limit_mag()]{.fn} no longer
converts the object name of the caller to lower case (it works on a
copy, as the other heliacal functions do);
[swe_get_ayanamsa_name()]{.fn} returns NULL for negative modes, as for
modes past the table; swetest -sid with a mode that has no name prints
"unknown" instead of "(null)".

**(m)** [swe_nod_aps()]{.fn} and [swe_nod_aps_ut()]{.fn} with
`SEFLG_SPEED`: the descending node, the perihelion and the aphelion were
computed with the Earth and the Sun of a moment up to some minutes earlier
(left over from the computation of the speed of the previous point), e.g.
Mars aphelion 4e-6 deg, Jupiter descending node 1.2e-4 deg, at most 7.5e-5
deg in the test suite. They now equal the values without `SEFLG_SPEED`,
which were always right; the ascending node was not affected. The fix is
also in the 3.01 line.

**(n)** Documentation: chapter 23 lists the new source files; 2.2 and 6.2: to change
the star file, [swe_close()]{.fn} is required before
[swe_set_ephe_path()]{.fn}.

## 28.4 Changes from version 3.01.00 to version 3.01.01

Bug fixes after reports on the mailing list. The programming interface
and the ephemeris files are unchanged, and the library is binary
compatible (libswe.so.1, the same DLL exports). Results change only in
the cases described here.

**(a)** Heliacal events, [swe_heliacal_ut()]{.fn} (8.17): the conjunction with
the Sun, from which the search for an event starts, was found by an
iteration that could end up to weeks away from the conjunction, near the
stations of Mercury. Evening lasts of Mercury were then days to weeks too
early or were missed, e.g. Sao Paulo (46.633 W, 23.55 S), start 1 Sep
2015: 3 Sep instead of 20 Sep 2015; start 13 Sep 1962: 8 Jan 1963 instead
of 26 Sep 1962. Now the conjunction is found by a search for the change
of sign of the longitude difference and bisection. Of 158040 searches
tested (Mercury, Venus, Mars, Jupiter, Saturn, Moon; 5 places; start
dates 1900 to 2100), 894 change, all evening lasts of Mercury; all others
are equal within 1 s. On the Moon path of the function, two error
buffers were read before anything was written into them; they are now
initialised.

**(b)** Apparent Moon ([swe_calc()]{.fn} and all functions that use it): at
each segment boundary of the Earth (EMB) in the ephemeris files the two
segments differ by some 10 m. During the light-time (1.3 s) after a
boundary, the Earth at the time of observation and the Earth at the time
of emission were taken from different segments, and the apparent Moon had
a step of up to 47 mas (mostly 5 to 20 mas; at all 30033 boundaries of
the files). [swe_mooncross_ut()]{.fn} did not return for a longitude inside
such a step. In these 1.3 s the Earth at the time of emission is now
computed from the segment of the time of observation; the step is below
0.005 mas, and all other results are unchanged (bit-identical).

**(c)** Fixed stars, [swe_fixstar()]{.fn}, [swe_fixstar2()]{.fn} and their
_ut and _mag variants (6.2): after [swe_close()]{.fn} and a new star file,
the functions returned the data of the old file for the star of their
last call; [swe_close()]{.fn} now clears these data. To change the star
file, [swe_close()]{.fn} is required before [swe_set_ephe_path()]{.fn}
(2.2, 6.2).

**(d)** Heliacal functions ([swe_heliacal_ut()]{.fn},
[swe_heliacal_pheno_ut()]{.fn}, [swe_vis_limit_mag()]{.fn}): the magnitude
of the last fixed star was kept after [swe_close()]{.fn} and a new star
file; [swe_close()]{.fn} now clears it. The name of a star whose magnitude
was not found was also kept, and the next call returned OK with
magnitude 0; the functions now return the error again.

**(e)** Built-in ephemeris: a successful call in the first day of a file
(taken from the previous, built-in file) left the message "SwissEph file
'sepl_12.se3' not found" in `serr`; `serr` is now empty. The positions
are unchanged.

## 28.5 Changes from version 3.00.01 to version 3.01.00

All data of the library are now in one structure (the state), which the
library functions pass on explicitly; the library has no other static or
global variables. The functions swe_X() are unchanged, binary compatible
and thread-safe as before.

**(a)** Contexts: a program can create further states of the library and
pass them to the new functions swe_ctx_X() (chapter 20). Existing
programs need no change. The DLLs export the context functions (chapter
19); the example program [swectx.c]{.file} shows their use (20.4).

**(b)** The eclipse, occultation, rise and set, Gauquelin sector and
heliacal functions no longer change the geographic position set with
[swe_set_topo()]{.fn} (see 11). Programs that relied on the old behaviour
must call [swe_set_topo()]{.fn} themselves.

Bug fixes found while the state was put into one structure:

**(c)** Settings made by the very first call of a program or thread were
lost. [swe_set_tid_acc()]{.fn}, [swe_set_delta_t_userdef()]{.fn} and
[swe_set_interpolate_nut()]{.fn} did not initialise the library; the
initialisation at the next call then erased the setting. Example:
[swe_set_tid_acc()]{.fn}(-20) as the first call, then
[swe_deltat_ex()]{.fn}: the tidal acceleration was -25.936 again.
Programs that call [swe_set_ephe_path()]{.fn} first were not affected.

**(d)** The fixed-star functions [swe_fixstar2()]{.fn},
[swe_fixstar2_mag()]{.fn}, [swe_fixstar()]{.fn} and
[swe_fixstar_mag()]{.fn} as the first call of a program or thread, without
[swe_set_ephe_path()]{.fn}: they searched the star file only in the current
directory, not in the default ephemeris path; with the file in the current
directory, the stars read were lost and the file remained open.

**(e)** Heliocentric fixed stars (`SEFLG_HELCTR`) used the Sun of an
earlier geocentric fixed-star call for the parallax, or none in a new
program or thread: Rigil Kentaurus in 2023 up to 11.7 mas off in
longitude.

**(f)** [swe_set_ephe_path()]{.fn} and [swe_set_jpl_file()]{.fn} set a
tidal acceleration given with [swe_set_tid_acc()]{.fn} back to automatic,
contrary to 10.3. Now it stays until [swe_set_tid_acc()]{.fn}
(`SE_TIDAL_AUTOMATIC`) or [swe_close()]{.fn}.

**(g)** Declarations for Visual Basic (windows/vb/swedecl.txt,
swedecl64.txt): checked against [swephexp.h]{.file}. Corrected: functions
without return value declared as Function ([swe_close()]{.fn},
[swe_set_sid_mode()]{.fn}, [swe_azalt()]{.fn} and others, now Sub), missing
parameters ([swe_d2l()]{.fn}, `geopos` of
[swe_lun_occult_when_loc()]{.fn} and, 32 bit,
[swe_sol_eclipse_when_loc()]{.fn}), wrong return types
([swe_difdegn()]{.fn}; 32 bit [swe_get_ayanamsa_ex()]{.fn},
[swe_get_ayanamsa_ex_ut()]{.fn}), a double declaration; the missing
declarations and those of the context functions added.

**(h)** Documentation: [swe_close()]{.fn} deletes the geographic position
and the sidereal mode (11, 12.1); the returned star name needs 81
characters with [swe_fixstar2()]{.fn} (6.2); `SE_ECL_ONE_TRY` belongs to the
parameter `backward` of the occultation functions, not to `ifl` (8.6); the
sequential star numbers count differently in [swe_fixstar()]{.fn} and
[swe_fixstar2()]{.fn} (6.2); the Perl
module is on GitHub (chapter 21); the empty chapter on Delphi was
removed, so the chapters after it have numbers one lower than in 3.00.01.

## 28.6 Changes from version 3.00.00 to version 3.00.01

Bug fixes and improvements after reports on the mailing list and by mail
in December 2026:

**(a)** [swe_heliacal_ut()]{.fn} returns ERR beyond the geographic
latitude 90 - obliquity - 0.6 deg (65.96 N or S in 2026): there the Sun
does not rise or set on some days of the year, and heliacal events need a
sunrise or sunset (see 8.17).

**(b)** Windows: the DLLs keep the data of the library per thread
(thread-local storage), as the library does on Linux and macOS (see
chapter 19). Several threads can compute at the same time; settings such
as [swe_set_ephe_path()]{.fn}, [swe_set_topo()]{.fn} or
[swe_set_sid_mode()]{.fn} apply only to the thread that calls them.
Before, all threads shared these data, and calculations in parallel
threads could crash.

**(c)** [swe_calc()]{.fn} and [swe_calc_ut()]{.fn} keep the precession
matrices of the last 8 dates (per thread). The results are identical; the
time per call, relative to 2.10.04, drops from 1.26 to 0.93 for the
planets with speed, from 1.25 to 1.20 for the Moon with speed and from
1.44 to 1.25 for topocentric positions (gcc -O2, Linux x86-64).

**(d)** The built-in ephemeris (1200 CE to 2400 CE) is read from memory
with fmemopen() also on macOS 10.13 or later and iOS 11 or later (before:
only with the GNU C library). Without fmemopen() (Windows, older macOS),
its data are copied into a temporary file once and kept until
[swe_close()]{.fn}; before, every opening of the file wrote 2.4 MB.

**(e)** [swe_get_current_file_data()]{.fn}: a file found through an
element "." of the ephemeris path is returned as `./sepl_18.se3`, so that
only the built-in ephemeris has a name without a directory (see 2.7).

**(f)** Programs and language bindings that pass the SE2 value 4 of
`SEFLG_MOSEPH` get the Swiss Ephemeris, as before; [swe_calc()]{.fn} now
returns `SEFLG_SWIEPH` instead of 4 (see 3.3.2).

**(g)** Fictitious bodies (e.g. the Uranian planets): the heliocentric
speed agrees with the position. Before, the heliocentric speeds in
longitude were wrong by several percent, e.g. Cupido on 1 Jan 2000
0.0039380 instead of 0.0038128 deg/day. The positions are unchanged.

**(h)** Sunshine houses (`'I'`): the declination of the Sun that
[swe_houses()]{.fn} keeps for [swe_house_pos()]{.fn} is now kept per
thread. Before, with several threads, [swe_house_pos()]{.fn} could use the
value of another thread.

**(i)** [swe_set_ephe_path()]{.fn}: the DE number is kept as an integer,
which removes the warnings C4244 of Microsoft's compiler. The results are
unchanged.

**(j)** Documentation of 3.00.00: 28.7 (j) gives the changes of Delta T
from 2020 on; the new items 28.7 (o) and (p) describe further changes
that move results compared with 2.10.04 (UTC after 2030, speeds,
topocentric positions, eclipses).

## 28.7 Changes from version 2.10.03 to version 3.00.00

Swiss Ephemeris 3 has the following new features and improvements:

**(a)** It provides ephemerides based on JPL ephemeris DE441 as a
default.

This means:

-   New compressed ephemeris files were created from JPL ephemeris DE441.
    They are named sepl\*.se3. Note the file extension .se**3**. These files
    contain ephemeris data for all the planets, the Sun, the Moon, and the
    main asteroids Ceres, Pallas, Juno, Vesta, Chiron, and Pholus.

    SE3 does not understand any files named sepl\*.se1, semo\*.se1, or
    seas\*.se1 any longer.
    Nevertheless, we also created files sepl\*.se1, semo\*.se1, and
    seas\*.se1 from DE441 for usage with SE2.

-   New ephemeris files for asteroids se99999\*.se1 were created using
    DE441 in our numerical integrator. The file name extension remains
    \*.se1, though.

-   Since November 2026, the asteroid files are computed with the 16
    perturbing asteroids used by JPL Horizons; 362 large asteroids and
    Kuiper Belt objects are taken from JPL's ephemeris SB441-N373, and
    Ceres, Pallas, Juno and Vesta in the files sepl\*.se3 from JPL's
    ephemeris SB441-N16.

-   New ephemerides of planetary moons were downloaded from JPL Horizons
    and compressed into sepm\*.se1 files.

    -   New ephemerides for the mean nodes and apsides were created that
        are consistent with the lunar ephemeris of DE441.
    -   (Sidereal time did not need to be updated.)

-   The Moshier ephemeris (`SE_MOSEPH`) **has been removed** from SE3.
    Instead, it contains built-in compressed DE441 ephemerides for the
    timerange 1200 CE - 2400 CE.

**(b)** The precession algorithm has been improved. Our precession model
Vondrak (2011) does not work well for dates in
the very remote past and future, where it provides ecliptic latitudes
considerably greater than 0.5" for the Sun. SE 3
makes a smooth transition to the precession model Owen (1990) for epochs
before 0 CE and after 4000 CE. This model
Owen 1990 is also used by JPL Horizons.

The differences between the old and the new precession model in ecliptic
longitude are as follows:

| Year | Arcsec SE3-SE2 |
|------------|--------------|
| 01.01.-12000 | 237.413 |
| 01.01.-10000 | 211.707 |
| 01.01.-8000 | 146.276 |
| 01.01.-6000 | 72.769 |
| 01.01.-4000 | 23.205 |
| 01.01.-3000 | 9.623 |
| 01.01.-2000 | 1.824 |
| 01.01.-1000 | -1.926 |
| 01.01. 0 | 0.000 |
| 01.01.1000 | 0.000 |
| 01.01.2000 | 0.000 |
| 01.01.3000 | 0.000 |
| 01.01.4000 | 0.000 |
| 01.01.5000 | 12.343 |
| 01.01.6000 | 14.797 |
| 01.01.7000 | 13.865 |
| 01.01.8000 | 8.625 |
| 01.01.9000 | -0.297 |
| 01.01.10000 | -10.235 |
| 01.01.11000 | -16.775 |
| 01.01.12000 | -15.105 |
| 01.01.13000 | -2.097 |
| 01.01.14000 | 21.790 |
| 01.01.15000 | 51.967 |
| 01.01.16000 | 81.192 |

**(c)** The function [swe_fixstar()]{.fn} provides speeds of the fixed stars
(like [swe_fixstar2()]{.fn}).

**(d)** The calculation of Delta T was updated:

-   Delta T values for recent years were added.

-   We updated Delta T for the years -720 to 1962 using the polynomials
given in:

Morrison, Zawilski, Hohenkerk and Stephenson, \"Addendum 2020 to
'Measurement of the Earth's rotation: 720 BC to AD 2015'\", Royal
Society Proceedings A, available from their website at

<https://royalsocietypublishing.org/rspa/article/477/2246/20200776/82346/Addendum-2020-to-Measurement-of-the-Earth-s>
(retrieved 18-oct-2026)

Many thanks to Ron Scott for making us aware of this publication. This
improves our Delta T by up to 3 min between 720 BCE and 1300 CE and
makes them agree with JPL Horizons.

-   In addition, we updated Delta T for the years before -720 using the
formula given by Horizons (65.62 + 31.351922682 \* T\^2, T = Julian centuries
since 1825 Jan 1.0) in its manual
(<https://ssd.jpl.nasa.gov/horizons/manual.html#frames>, retrieved
18-oct-2026) in the chapter "Universal Time (TDB -\> UT Conversion)".

The changes of Delta T in SE 3.00 (SE 2.10.04) versus SE 2.10.03 (which
roughly correspond differences between Horizons versus former versions
of SE) are as follows:

| Year | Difference SE3.00.00/2.10.04 vs. SE2.10.03 |
|---|---|
| -8000 | -10259 s |
| -1000 | -328 s |
| -700 - +1300 | \< +/-190 s |
| 1300 - 1700 | \< +/- 55 s |
| 1700 - 1900 | \< +/- 0.3 s |
| 1900 - 1962 | \< 0.01 s |
| 1962 - 2020 | 0.000000 s |

The differences between SE3 and Horizons in Delta T are now:

| Year | Difference SE3.00.00/2.10.04 vs. Horizons |
|---|---|
| -10000 | \< 0.2 sec |
| -720 | \< 0.00005 sec |
| 800 | \< 0.00001 sec |
| 1600 | \< 0.000001 sec |

The differences between SE3 and Horizons are greater after 1962, namely
several 0.1 sec. This is because from this year on, Horizons gives Delta
T relative to UTC whereas SE gives it relative to UT1.

-   For future dates, Horizons uses a constant value of Delta T, whereas
SE uses a parabola from of Stephenson (1997; p. 507), with a
modification that avoids a jump at the end of current measurements and
short-term estimations.

-   The function adjust_for_tidacc(), which adjusts Delta T to the
ephemeris used, was improved according to:

<https://webspace.science.uu.nl/~gent0113/deltat/deltat_modern.htm>
(retrieved 18-oct-2026)

This "effect" was already handled in SE2, however with a lower accuracy
formula from AA page K8.

The changes resulting from this are minimal:

| Year | diff(ΔT) (SE3.0-SE2.10) |
|------|------------------------|
| -10000 | -0.989 sec |
| -5000 | -0.354 sec |
| 0 | -0.039 sec |
| 1956 | -0.000 sec |

**(e)** The program code for handling the file leap seconds file
[seleapsec.txt]{.file} was removed as the CGPM decided in 2026 that there won't
be any future leap seconds.

**(f)** Heliocentric positions (`SEFLG_HELCTR`) include the aberration
caused by the motion of the Sun around the barycentre of the solar
system (up to about 0.01"), for the planets, the Earth, the Moon and
the asteroids, as JPL Horizons does (general documentation, Appendix C,
Test 4). Planetary moons and centers of body stay without it. SE2 gave
astrometric heliocentric positions; with SE3 add `SEFLG_NOABERR` to get
them. Accordingly, [swe_calc()]{.fn} no longer returns `SEFLG_NOABERR` for
heliocentric positions of these bodies.

**(g)** The distance speed of the fixed stars (`xx[5]` of
[swe_fixstar()]{.fn}, [swe_fixstar_ut()]{.fn}, [swe_fixstar2()]{.fn} and
[swe_fixstar2_ut()]{.fn}) is now computed from the geometric position and
velocity of the star relative to the observer; aberration and light
deflection do not change the distance. Before, it came from numerical
differences of positions as long as the distance of the star and contained
rounding noise, up to 100 % of the value for distant stars (Polaris).
Positions and angular speeds are unchanged.

**(h)** The functions for solar eclipses, lunar eclipses and occultations
and [swe_pheno()]{.fn} compute the angle between two directions with
`atan2()` instead of `acos()`, which is accurate also for very small
angles. Near 0, `acos()` had steps of about 1 milliarcsecond, and
attributes at the maximum of an eclipse or occultation, e.g. `attr[0]`,
jumped by up to 2.5e-5 between neighbouring times. In the test suite
setest, attributes changed by at most 3.1e-7 and times by at most
4.7e-10 days (40 microseconds).

**(i)** The header files [swephexp.h]{.file}, [sweph.h]{.file} and
[sweodef.h]{.file} contain only ASCII characters. Tools that read them with
another encoding than UTF-8 (e.g. Python on Windows) failed on some
comments. The degree sign `ODEGREE_STRING` is written as `"\302\260"`,
the same UTF-8 bytes as before.

**(j)** Delta T: the predictions 2027-2033 of the built-in table (USNO,
2022) were replaced by one value for 2027.0 from IERS Bulletin A of
26 November 2026; after 2027 the polynomial takes over. Compared with
2.10.04, Delta T changes from mid-2020: by less than 0.006 s until 2024,
then by +0.02 s (mid-2025), +0.06 s (2026.0), +0.13 s (mid-2026) and up
to +0.19 s in 2027-2029, and by -0.28 s to -0.01 s from 2031 to 2132.
This moves house cusps, topocentric positions and times of events from
2020 on.
In 2026-2027 the new values are within 0.06 s of the IERS values (before:
up to 0.26 s below). See 9.2 for UTC and UT1 without leap seconds.

**(k)** The file [swe_deltat.txt]{.file} (10.5) is now found in the
ephemeris path also when Delta T is computed before the path has been
set, e.g. when the first call of a program is [swe_calc_ut()]{.fn} or
[swe_deltat()]{.fn}. Before, the file was then searched only in the
current directory and ignored for the whole run of the program, unless
[swe_set_ephe_path()]{.fn} or [swe_calc()]{.fn} had been called first.

**(l)** Windows: the folder windows of the repository contains the DLLs
swedll32.dll and swedll64.dll with import libraries, the programs
swetest.exe and swevents.exe (64 bit) and the sample program
swewin32.exe (32 bit); see chapter 19. The DLLs have the same names
and export the same functions as the DLLs of SE 2.10.04. In a DLL,
[swe_get_library_path()]{.fn} now returns the path of the DLL, as
described in 2.6 (before, it returned the path of the program). The
prototypes in [swedll.h]{.file} now agree with [swephexp.h]{.file} for
all exported functions.

**(m)** Sidereal houses with the projection on the ecliptic of t0 or on
the solar system plane (`SE_SIDBIT_ECL_T0`, `SE_SIDBIT_SSY_PLANE`): an
angle near 0 is now computed without the loss of precision of acos();
the cusps change by at most 0.0004 arcsec near the reference date t0.

**(n)** swevents: the option -edirPATH (listed in the help, but not
handled before) sets the ephemeris path; swevents calls only exported
functions, so that it can also be linked with the DLL.

**(o)** UTC after 2030: SE3 takes the table of leap seconds as complete
(UTC = TAI - 37 s for all later dates; see 9.2), as decided by the CGPM
in 2026 (continuous UTC from 20 May 2027). 2.10 treated an input time as
UT1 as soon as UT1 - UTC would exceed 1 s. For the same civil time,
[swe_utc_to_jd()]{.fn} of SE3 therefore returns an earlier instant than
2.10, from September 2030 on: by 1 s, 6 s in 2050, 24 s in 2100, 94 s in
2200, 13 minutes in 2500, 54 minutes in 3000 and 2 hours in 3500. The
cause is not Delta T (it differs by less than 0.3 s between 2.10.04 and
SE3) but this rule. Programs that want the 2.10 rule can take a civil
time as UT1 when UT1 - UTC would exceed 1 s (about 2030 and later):
compute `tjd_ut` from it with [swe_julday()]{.fn} and call
[swe_calc_ut()]{.fn} (see 9.2).

**(p)** Further changes that move results, with their size compared with
2.10.04 over 1 - 3500 CE ("reported": measured by a user, Dec. 2026, not
yet by us):

-   Apparent speeds: the change of the light-time is taken over 0.001 day
    instead of 1 day (`LT_SPEED_INTV`): up to 0.030"/day for Mercury,
    0.006"/day for Venus, 0.0018"/day for Mars, 0.0004"/day for Jupiter -
    Pluto.
-   Moon: the light-time is computed with a second pass, with the distance
    at t - dt, as for the planets: 1.5 - 2 mas (3 - 4 m); the speed
    contains the rate of the light-time: up to 7.6e-5 deg/day (reported).
-   Ecliptic speeds contain the rate of the obliquity: about 1e-6 deg/day
    (reported).
-   The precession of the speed uses the rate of the whole precession
    matrix (before: the rate in longitude only): up to 4e-7 deg/day.
-   Aberration of the speed: only the part of the Earth's acceleration
    perpendicular to the direction of the body is used (no change of
    output found, reported).
-   Topocentric observer on the WGS84 ellipsoid: the observer moves by
    0.40 - 0.46 m, the topocentric Moon by about 0.0002" (reported).
-   Topocentric observer on the true pole and equator, with apparent
    sidereal time and the frame bias: topocentric distances change by
    100 - 260 m, the topocentric Moon by up to 0.16"; the Moon agrees
    better with JPL Horizons (reported).
-   Topocentric speeds agree with the positions, for the Moon to
    0.19"/day; 2.10.04 was off by up to 23"/day (reported).
-   Greatest eclipse according to NASA's definition (minimum distance of
    the shadow axis): solar eclipses up to 3.8 s in central and 10.4 s in
    very shallow partial eclipses, lunar eclipses up to 11.0 s, most in
    total eclipses with the Moon near the shadow axis. The times agree
    with NASA's Five Millennium catalogs. 49 solar eclipses change their
    type: 26 total to hybrid, 19 hybrid to annular, 3 partial to annular,
    1 partial to total.
-   Place of greatest eclipse: the point of the shadow axis on the
    ellipsoid; topocentric times of solar eclipses change by up to 6 s
    (reported).
-   Kronos: semi-axis 64.81690 AU instead of 64.81960 AU in the built-in
    elements, as in [seorbel.txt]{.file}. Only without
    [seorbel.txt]{.file} in the ephemeris path: Kronos moves by up to 32"
    in 1901 - 2100 and by up to 300" at the ends of the time range
    (reported); with the [seorbel.txt]{.file} of the distribution nothing
    changes.
-   Saturn's magnitude takes the ring tilt as 0 when the Earth and the Sun
    are on opposite sides of the ring plane: up to 0.046 mag; Saturn's
    heliacal events move by up to 5.6 s (reported).

## 28.8 Changes from version 2.10.03 to version 2.10.04 

-   SE now provides ephemerides based on JPL ephemeris DE441 as a
default.

We created new files sepl\*.se1, semo\*.se1, and seas\*.se1 from DE441
for usage with SE2.

-   We fixed a bug which caused a small error (\< 1") in the position of
the Moon at the boundaries of the semo\*.se files.

-   We updated Delta T. For details on this, please study the notes above
under "Changes from version 2.10.03 to version 3.00.00".

## 28.9 Changes from version 2.10.02 to 2.10.03

A bug was fixed in function [swe_lun_eclipse_when()]{.fn} which had lead to
missing lunar eclipses between the years 776 and 967 CE.

The calculation of Moon\`s magnitude for large phase angles (when Moon
is close to Sun) has been improved.

## 28.10 Changes from version 2.10.01 to 2.10.02

New functions were added, to find crossings of planets over fixed
positions:

-   [swe_solcross()]{.fn}

-   [swe_mooncross()]{.fn}

-   [swe_mooncross_node()]{.fn}

-   [swe_helio_cross()]{.fn}

## 28.11 Changes from version 2.10 to 2.10.01

1\. An old bug in the lunar ephemeris with (`iflag` & `SEFLG_SWIEPH`) was
fixed. It resulted from the fact that a different ecliptic obliquity
J2000 was used in the packing and unpacking of the ephemeris data
(function sweph.c:rot_back()). The difference between the two was
0.042\". Many thanks to Hal Rollins for finding and reporting this
problem.

2\. Correct handling of new JPL Ephemeris DE441, using the lunar tidal
acceleration (deceleration) -25.936 \"/cent\^2 (according to Jon
Giorgini/JPL\'s Horizons System).

3\. Deltat T was updated for current years.

4\. A minor bug in [swe_calc_pctr()]{.fn} was fixed: The function did not work
correctly with asteroids and (`iflag` & `SEFLG_JPLEPH`), resulting in the
error message \"Ephmeris file seas_18.se1 is damaged (2)\".

5\. Bug in swe_rise_set() with fixed stars reported by Ricardo Ric was
fixed.

## 28.12 Changes from version 2.09.03 to 2.10

New features:

-   ephemerides of center of body (COB) of planets
-   ephemerides of some planetary moons
-   planetocentric ephemerides using the function [swe_calc_pctr()]{.fn}
-   function [swe_get_current_file_data()]{.fn} for time range of \*.se1
ephemeris files.

## 28.13 Changes from version 2.09.02 to 2.09.03

Three minor bug fixes:

-   An initialization `*serr` = \'\\0\'; was missing in function
    [swe_calc()]{.fn}, which could lead to crashes where error messages were
    written.

-   Sidereal positions of asteroids were wrong with ayanamshas 9-16,
    21-26, 37, 38, 41, 42. (Namely, all ayanamshas whose initial date is
    given in UT.)

-   Asteroids with `ipl` > 10000 (`SE_AST_OFFSET`): calculating with several
    different ayanamshas after each other did not work properly.

## 28.14 Changes from version 2.09.01 to 2.09.02

New functions [swe_houses_ex2()]{.fn} and [swe_houses_armc_ex2()]{.fn} can calculate
speeds ("daily motions") of house cusps and related points.

## 28.15 Changes from version 2.09 to 2.09.01

Bugfix for improved Placidus house cusps near polar circle.

## 28.16 Changes from version 2.08 to 2.09

This release provides new values for Delta T in 2020 and 2021, an
improved calculation of Placidus house cusps near the polar circles, new
magnitudes for the major planets, improved sidereal ephemerides, and a
few new ayanamshas.

> 1\. Our calculation of Placidus house positions did not provide
> greatest possible precision with high geographic latitudes (noticed by
> D. Senthilathiban). For details, see further below.

> 2\. New magnitudes according to Mallama 2018 were implemented. The new
> values agree with JPL Horizons for all planets except Mars, Saturn,
> and Uranus. Deviations form Horizons are \< 0.1m for Mars, \< 0.02m
> for Saturn and \< 0.03m for Uranus.

> 3\. New values for Delta T have been added for 2020 and 2021 (the
> latter estimated).

Sidereal astrology:

A lot of work has been done for more correct calculation of ayanamshas.

4\. Improved general documentation:

-   theory of ayanamsha in general
-   about Lahiri ayanamsha
-   about ayanamsha data in IAE, IENA, RP

> These parts of the documentation have been improved considerably.
> Important contributions were made by D. Senthilathiban and A.K. Kaul.

(Thank you very much, indeed!)

> *If questions arise concerning the reproducibility of ayanamsha values
> as given in IAE, IENA, or Rashtriya Panchang, please study Appendix E
> in the general documentation.*

> 5\. Small corrections were to some ayanamshas whose original
> definition was based on an old precession model such as Newcomb or IAU
> 1976:

ayanamsha correction prec. model

0 Fagan-Bradley 0.41256" Newcomb

1 Lahiri -0.13036" IAU 1976

3 Raman 0.82800" Newcomb

5 Krishnamurti 0.82800" Newcomb

> 6\. Additional, very small, corrections were made with the follwoing
> ayanamshas:

-   Fagan/Bradley (0): Initial date is Besselian, i.e. 2433282.42346
instead of 2433282.5.

> \- Lahiri (1): Correction for nutation on initial date was slightly
> improved in agreement with IAE 1985, namely nutation Wahr (1980)
> instead of nutation IAU2000B.

> \- DeLuce (2): DeLuce assumed zero ayanamsha at 1 Jan. 1 BCE, but used
> Newcomb precession to determine the ayanamsha for current epochs. The
> ayanamsha is now based on modern precession. The correction amounts to
> about 22\".

7\. New ayanamshas:

-   Krishnamurti/Senthilathiban, `SE_SIDM_KRISHNAMURTI_VP291` 45
-   Lahiri 1940, `SE_SIDM_LAHIRI_1940` 43
-   Lahiri 1980, `SE_SIDM_LAHIRI_VP285` 44
-   Lahiri ICRC `SE_SIDM_LAHIRI_ICRC` 46

> The three additional Lahiri ayanamshas are not really important. They
> were needed for testing and understanding the history of this
> aynamasha, and for the same reason they should also be kept. Our
> hitherto Lahiri ayanamsha (`SE_SIDM_LAHIRI` = 1) is still the official
> Lahiri ayanamsha as used in Indian Astronomical Ephemeris (IAE) since
> 1985.

8\. Option for ayanamsha calculation relative to ecliptic of date.

```
#define SE_SIDBIT_ECL_DATE 2048
```

With swetest, the option -sidbit2048 can be used. (To be used by those
only who understand it.)

Other issues:

> 9\. When house calculation fails (which can happen with Placidus,
> Gauquelin, Koch, Sunshine houses), then the house functions return
> error but nevertheless provide Porphyry house cusps. Until now,
> swetest did so silently, without any warning. It now writes a warning.

> 10\. Bug fix in function swehouse.c:[swe_house_pos()]{.fn}: Corrected double
> hcusp\[36\] to double hcusp\[37\].

> 11\. Bug fix in function [swe_refrac_extended()]{.fn}, calculating true
> altitude from apparent altitude (`SE_APP_TO_TRUE`): Function now
> correctly returns true altitude if apparent altitude is greater or
> equal to the dip of the horizon.

> 12\. Bug fix in function [swe_get_planet_name()]{.fn} when used for
> asteroids. If the file s\*.se1 was older than 2005, then the function
> provided a name string beginning with \"? \".

> 13\. Behaviour of occultation functions with fixed stars: `attr[0]`
> and `attr[2]` (fraction of diameter or disk occulted by the Moon) now
> have the value 1 (in previous versions they had value 100). The new
> value is consistent with those given with occultations of planetary
> disks.

> 14\. The function [swe_calc()]{.fn} near its beginning set `serr` = \'\' in
> versions up to 2.08. This destroyed possible warnings written into it
> in the calling function [swe_calc()]{.fn}.

> 15\. Perl-Swisseph:

> \- Functions [swe_sol_eclipse_where()]{.fn}, [swe_sol_eclipse_how()]{.fn},
> [swe_lun_eclipse_how()]{.fn} now provide Saros numbers, in the array `attr` as
> well as in the variables `saros_series` and `saros_no`.

> \- Functions [swe_lun_eclipse_when()]{.fn} now also provide start and end
> times `ecl_begin` und `ecl_end` (as with sol_eclipse_when_glob()).

**Concerning the improvement of Placidus house cusps:**

Before Swiss Ephemeris 2.09, the Placidus house cusps were calculated
with only two iterations. This resulted in an accuracy of 1 arcsec until
about the geographic latitude 56°. On higher latitudes, the error was
greater for some cusps and for some time of the day. For latitudes
extremely close to the polar circle the error could even become greater
than a degree.

This problem has been fixed by using a variable number of iterations,
which stops when the cusp converges, with n = 100 as maximum number of
iterations. If the iteration does not converge with this maximum of
iterations, we switch to Porphyry cusps and return a warning.

Example:

*Old calculation with SE 2.08:*

sweph2.08/swetest -b26.1.2000 -ut8:08 -house30,66.562,P -p

date (dmy) 26.1.2000 greg. 8:08:00 UT version 2.08

UT: 2451569.838888889 delta t: 63.849300 sec

TT: 2451569.839627885

geo. long 30.000000, lat 66.562000, alt 0.000000

Epsilon (t/m) 23°26\'16.2121 23°26\'21.3741

house 1 93°10\'50.7734

house 2 93°35\'32.4962

house 3 94°45\' 1.3614

house 4 96°22\'19.2129

house 5 99°30\'38.8122

house 6 107°41\'47.9654

*New calculation with SE 2.09:*

swetest -b26.1.2000 -ut8:08 -house30,66.562,P -p

date (dmy) 26.1.2000 greg. 8:08:00 UT version 2.08.00a

UT: 2451569.838888889 delta t: 63.849300 sec

TT: 2451569.839627885

geo. long 30.000000, lat 66.562000, alt 0.000000

Epsilon (t/m) 23°26\'16.2121 23°26\'21.3741

Nutation -0° 0\'13.1306 -0° 0\' 5.1621

Houses system P (Placidus) for long= 30° 0\' 0.0000, lat= 66°33\'43.2000

house 1 93°10\'50.7734

house 2 93°35\'32.4962

house 3 94°45\' 1.3614

house 4 96°22\'19.2129

house 5 99°34\' 5.9429

house 6 109°14\' 4.4696

## 28.17 Changes from version 2.07.01 to 2.08

This release provides a number minor bug fixes and cleanups, an update
for current Delta T, a few little improvements of swetest and three new
ayanamshas.

Fixed star functions:

-   Wrong distance values in the remote past or future were corrected.

Position values were not affected by this bug.

-   Inaccurate speed values of fixed star functions were corrected.

The nutation component was missing.

-   When sepl\*/semo\* are not installed, [swe_fixstar2()]{.fn} now defaults to
    the Moshier ephemeris. With version 2.07\*, it has returned error.

-   Repeated call of [swe_fixstar_mag()]{.fn} did not work correctly with SE
    2.07\*. Now it does.

-   The AU constant has been updated to the current IAU standard. This
    change does not have any noticeable effect on planetary or star
    positions.

Ayanamshas:

-   New ayanamshas were added:

`SE_SIDM_GALCENT_COCHRANE` (David Cochrane)

`SE_SIDM_GALEQU_FIORENZA` (Nick Anthony Fiorenza)

`SE_SIDM_VALENS_MOON` (Vettius Valens, 2nd century CE)

For information on these, please look them up in the general
documentation of the Swiss Ephemeris.

-   Kugler ayanamshas were corrected:

E = -3;22 in source corresponds ayanamsha ay = 5;40

E = -4;46 in source corresponds ayanamsha ay = 4;16

E = -5;37 in source corresponds ayanamsha ay = 3;25

(Nobody has noticed this error for 20 years.)

Other stuff:

-   [swe_houses_ex()]{.fn} now also understands `iflag` & `SEFLG_NONUT`. This could
    be relevant for the calculation of sidereal house cusps.

-   [swe_pheno()]{.fn} and [swe_pheno_ut()]{.fn}: the functions now return the correct
    ephemeris flag.

-   [swe_split_deg()]{.fn} has had a problem if called with

`SE_SPLIT_DEG_ROUND_SEC` or `SE_SPLIT_DEG_ZODIACAL`:

Sometimes, it provided sign number 12 when a position was rounded to
360°. This was wrong because sign numbers are defined as 0 - 11. This is
a very old bug. From now on, only sign numbers 0 - 11 can occur.

A similar error occurred with `SE_SPLIT_DEG_ROUND_SEC` and
`SE_SPLIT_DEG_NAKSHATRA`, where only nakshatra numbers 0 - 26 should be
returned, no 27.

-   Macros EXP16, `USE_DLL16` und `MAKE_DLL16` for very old compilers were
    removed.

Improvements of swetest:

-   With calculations depending on geographic positions such as risings
    and local eclipses, an output line indicating the geographic
    position has been added. Those who use swetest system calls in their
    software (which we actually do not recommend) should test if this
    does not create.

-   The output header of swetest now shows both true and mean epsilon.

-   swetest option -sidudef\[`jd`,ay0,\...\] allows user-defined
    ayanamsha. For detailed info about this option call swetest -h.

All new DLLs and executables were created with Microsoft Visual Studio
2015 (version 14.), no longer with MinGW on Linux. The usage of MinGW
since Swiss Ephemeris version 2.05 had caused difficult problems for
some of our users. We hope that these problems will now disappear.

## 28.18 Changes from version 2.07 to 2.07.01

-   Changes for compatibility with Microsoft Visual C. Affected
    functions are: [swe_fixstar2()]{.fn}, [swe_fixstar2_ut()]{.fn},
    [swe_fixstar2_mag()]{.fn}.

-   Minor bugfixes in the functions [swe_fixstar_ut()]{.fn}, [swe_fixstar2_ut()]{.fn}
    and [swe_fixstar2()]{.fn}. In particular, calls of the \_ut functions with
    sequential star numbers did not work properly. This was an older
    bug, introduced with version 2.02.01 (where it appeared in function
    [swe_fixstar_ut()]{.fn}).

-   Wrong leap second (20171231) removed from swedate.c. Affected
    functions were: [swe_utc_to_jd()]{.fn}, [swe_jdet_to_utc()]{.fn},
    [swe_jdut1_to_utc()]{.fn}.

## 28.19 Changes from version 2.06 to 2.07

-   Greatly enhanced performance of [swe_rise_trans()]{.fn} with calculations
    of risings and settings of planets except for high geographic
    latitudes.

-   New functions [swe_fixstar2()]{.fn}, [swe_fixstar2_ut()]{.fn}, and
    [swe_fixstar2_mag()]{.fn} with greatly increased performance. Important
    additional remarks are given further below.

-   Fixed stars data file [sefstars.txt]{.file} was updated with new data from
    SIMBAD database.

-   [swe_fixstar()]{.fn}: Distances (in AU) and daily motions of the stars have
    been added to the return array. The daily motions contain components
    of precession, nutation, aberration, parallax and the proper motions
    of the stars. The usage of correct fixed star distances leads to
    small changes in fixed star positions and calculations of
    occultations of stars by the Moon (in particular
    [swe_lun_occult_when_glob()]{.fn}).

To transform the distances from AU into lightyears or parsec, please use
the following defines, which are in [swephexp.h]{.file}:

```
#define AUNIT_TO_LIGHTYEAR (1.0/63241.077088071)
#define AUNIT_TO_PARSEC (1.0/206264.8062471)
```

-   There was a bug with daily motions of planets in sidereal mode: They
    contained precession! (Nobody ever noticed or complained for almost
    20 years!)

-   In JPL Horizons mode, the Swiss Ephemeris now reproduces apparent
    position as provided by JPL Horizons with an accuracy of a few
    milliseconds of arc for its *whole time range*. Until SE 2.06 this
    has been possible only after 1800. Please note, this applies to JPL
    Horizons mode only (`SEFLG_JPLHOR` and `SEFLG_JPLHOR_APPROX` together
    with an original JPL ephemeris file; or swetest -jplhor, swetest
    -jplhora). Our default astronomical methods are those of IERS
    Conventions 2010 and Astronomical Almanac, *not* those of JPL
    Horizons.

-   After consulting with sidereal astrologers, we have changed the
    behavior of the function [swe_get_ayanamsa_ex()]{.fn}. See programmer\'s
    documentation swephprg.htm, chap. 10.2. Note this change has no
    impact on the calculation of planetary positions, as long as you
    calculate them using the sidereal flag `SEFLG_SIDEREAL`.

-   New ayanamsha added:

\"Vedic\" ayanamsha according to Sunil Sheoran (`SE_SIDM_TRUE_SHEORAN`)

It must be noted that in Sheoran\'s opinion 0 Aries = 3°20\' Ashvini.
The user has to carry the responsibility to correctly handle this
problem. For calculating a planet\'s nakshatra position correctly, we
recommend the use of the function [swe_split_deg()]{.fn} with parameter
`roundflag` \|= `SE_SPLIT_DEG_NAKSHATRA` or `roundflag` \|= 1024. This will
handle Sheoran's ayanamsha correctly.

For more information about this and other ayanamshas, I refer to the
general documentation chap. 2.7 or my article on ayanamshas here:
<https://www.astro.com/astrology/in_ayanamsha_e.htm>

-   Function [swe_rise_trans()]{.fn} has two new flags:

`SE_BIT_GEOCTR_NO_ECL_LAT` 128 /\* use geocentric (rather than
topocentric) position of object and ignore its ecliptic latitude \*/

`SE_BIT_HINDU_RISING` /\* calculate risings according to Hindu astrology
\*/

-   Of course, as usual, leap seconds and Delta T have been updated.

-   Calculation of heliacal risings using [swe_heliacal_ut()]{.fn} now also
    works with Bayer designations, with an initial comma, e.g. ",alTau".

-   Problem left undone:

Janez Križaj noticed that in the remote past the ephemeris of the Sun
has some unusual ecliptic latitude, which amounts to +-51 arcsec for the
year -12998. This phenomenon is due to an intrinsic inaccuracy of the
precession theory Vondrak 2011 and therefore we do not try to fix it.
While the problem could be avoided by using some older precession theory
such as Laskar 1986 or Owen 1990, we give preference to Vondrak 2011
because it is in very good agreement with precession IAU2006 for recent
centuries. Also, the "problem" (a very small one) appears only in the
very remote past, not in historical epochs.

Important additional information on the new function [swe_fixstar2()]{.fn} and
its derivatives with increased performance:

Some users had criticized that [swe_fixstar()]{.fn} was very inefficient
because it reopened and scanned the file [sefstars.txt]{.file} for each fixed
star to be calculated. With version 2.07, the new function
[swe_fixstar2()]{.fn} reads the whole file the first time it is called and
saves all stars in a sorted array of structs. Stars are searched in this
list using the binary search function bsearch(). After a call of
[swe_close()]{.fn} the data will be lost. A new call of [swe_fixstar2()]{.fn} will
reload all stars from [sefstars.txt]{.file}.

The declaration of [swe_fixstar2()]{.fn} is identical to old [swe_fixstar()]{.fn}, but
its behavior is slightly different:

Fixed stars can be searched by

-   full traditional name

-   Bayer/Flamsteed designation

-   traditional name with wildcard character \'%\'

(With previous versions, search string \"aldeb\" provided the star
Aldebaran. This does not work anymore. For abbreviated search strings, a
'%' wildcard must, be added, e.g. \"aldeb%\".)

With the old [swe_fixstar()]{.fn}, it was possible to use numbers as search
keys. The function then returned the n-th star it found in the list.
This functionality is still available in the new version of the
function, but the star numbering does no longer follow the order of the
stars in the file, but the order of the sorted Bayer designations.
Nevertheless this feature is very practical if one wants to create a
list of all stars.

```
for i=1; i<10000; i++) { // choose any number greater than number of lines (stars) in file
sprintf(star, "%d", i);
returncode = swe_fixstar2(star, tjd, ...);
... whatever you want to do with the star positions ...
if (returncode == ERR)
break;
}
```

## 28.20 Changes from version 2.05.01 to 2.06

New calculation of Delta T, according to:

Stephenson, F.R., Morrison, L.V., and Hohenkerk, C.Y., \"Measurement of
the Earth\'s Rotation: 720 BCE to CE 2015\", published by Royal Society
Proceedings A and available from their website at

<https://royalsocietypublishing.org/doi/10.1098/rspa.2016.0404>
(retrieved 6 April 2026).

<https://web.archive.org/web/20221216163810/http://astro.ukho.gov.uk/nao/lvm/>
(retrieved in web archive 6 April 2026)

<https://web.archive.org/web/20180601072005/http://astro.ukho.gov.uk/nao/lvm/Table-S15.txt>
(retrieved in web archive 6 April 2026)

This publication provides algorithms for Delta T from 721 BCE to 2016 CE
based on historical observations of eclipses and occultations, as well
as a parabolic function for epochs beyond this time range.

The new Swiss Ephemeris uses these algorithms before 1 Dec. 1955 and
then switches over to values provided by Astronomical Almanac 1986(etc.)
pp. K8-K9 and values from IERS.

Delta T values from 1973 to today have been updated by values from IERS,
with four-digit accuracy. Two small bugs that interpolates these
tabulated data have been fixed. Changes in Delta T within this time
range are smaller than 5 millisec. The accuracy possible with 1-year
step width is about 0.05 sec. For better accuracy, we would have to
implement a table of monthly or daily delta t values.

Time conversions from or to UTC take into account the leap second of 31
Dec 2016.

Minor bug fixes in heliacal functions. E.g., heliacal functions now work
with ObjectName in uppercase or lowercase.

Function [swe_house_pos()]{.fn} now provides geometrically correct planetary
house positions also for the house methods I, Y, S (Sunshine, APC,
Scripati).

House method N (1 = 0° Widder) did not work properly with some sidereal
zodiac options.

[swe_houses_ex()]{.fn} with sidereal flag and rarely used flags
`SE_SIDBIT_ECL_T0` or `SE_SIDBIT_SSY_PLANE` returned a wrong ARMC.

Better behavior of swetest -rise in polar regions.

swetest understands a new parameter -utcHH:MM:SS, where input time is
understood as UTC (whereas -utHH:MM:SS understands it as UT1). Note:
Output of dates is always in UT1.

About 110 fixed stars were added to file [sefstars.txt]{.file}.

**Resulting differences from older versions**

Swiss Ephemeris 2.06 has a new Delta T algorithm based on:

-   Stephenson, F.R., Morrison, L.V., and Hohenkerk, C.Y., \"Measurement
    of the Earth\'s Rotation: 720 BCE to CE 2015\", Royal Society
    Proceedings A, 7 Dec 2016,

<https://royalsocietypublishing.org/doi/10.1098/rspa.2016.0404>
(retrieved 6 april 2026)

The Swiss Ephemeris uses it for calculations before 1948.

Differences resulting from this update are shown in Chapter 7 on Delta
T.

[Differences in ΔT, SE 2.06 -- SE 2.05 (new -- old)]{.ul}

(with resulting differences for lunar and solar ephemerides calculated
in UT)

| Year | ΔT sec | Difference in ΔT (new-old) | L (Moon) | L (Sun) |
|-----|-------|---------------------------|--------|-------|
| -3000 | 75051 | 1174 | 644\" | 48\" |
| -2500 | 60203 | 865 | 475\" | 36\" |
| -2000 | 46979 | 588 | 323\" | 24\" |
| -1500 | 35377 | 342 | 188\" | 14\" |
| -1000 | 25398 | 129 | 71\" | 5\" |
| -900 | 23596 | 90 | 49\" | 4\" |
| -800 | 21860 | 52 | 29\" | 2\" |
| -700 | 20142 | -31 | -17\" | -1\" |
| -600 | 18373 | -229 | -126\" | -9\" |
| -500 | 16769 | -325 | -179\" | -13\" |
| -400 | 15311 | -119 | -65\" | -5\" |
| -300 | 13981 | -5 | -3\" | -0\" |
| -200 | 12758 | 50 | 27\" | 2\" |
| -100 | 11623 | 62 | 34\" | 3\" |
| 0 | 10557 | 43 | 24\" | 2\" |
| 100 | 9540 | 6 | 3\" | 0\" |
| 200 | 8554 | -31 | -17\" | -1\" |
| 300 | 7578 | -53 | -29\" | -2\" |
| 400 | 6593 | -62 | -34\" | -3\" |
| 500 | 5590 | -81 | -45\" | -3\" |
| 600 | 4596 | -110 | -60\" | -5\" |
| 700 | 3649 | -135 | -74\" | -6\" |
| 800 | 2786 | -145 | -80\" | -6\" |
| 900 | 2045 | -135 | -74\" | -6\" |
| 1000 | 1464 | -94 | -52\" | -4\" |
| 1100 | 1063 | -13 | -7\" | -1\" |
| 1200 | 802 | 76 | 42\" | 3\" |
| 1300 | 625 | 141 | 77\" | 6\" |
| 1400 | 473 | 157 | 86\" | 6\" |
| 1500 | 292 | 97 | 53\" | 4\" |
| 1600 | 89 | -29 | -16\" | -1.2\" |
| 1700 | 14 | 6.5 | 3.6\" | 0.27\" |
| 1800 | 19 | 5.3 | 2.9\" | 0.22\" |
| 1900 | -2.0 | 0.78 | 0.43\" | 0.03\" |
| 1920 | 22 | 0.47 | 0.26\" | 0.02\" |
| 1940 | 24 | 0.10 | 0.05\" | 0.00\" |
| 1960 | 33 | 0.00 | 0.00\" | 0.00\" |
| 1970 | 40 | 0.00 | 0.00\" | 0.00\" |
| 1980 | 51 | 0.00 | 0.00\" | 0.00\" |
| 1990 | 57 | 0.00 | 0.00\" | 0.00\" |
| 2000 | 64 | 0.00 | 0.00\" | 0.00\" |
| 2010 | 66 | 0.00 | 0.00\" | 0.00\" |
| 2020 | 70 | 0.00 | 0.00\" | 0.00\" |
| 2030 | 74 | -5.9 | -3.3\" | -0.24\" |
| 2040 | 76 | -21 | -12\" | -0.87\" |
| 2050 | 78 | -37 | -20\" | -1.5\" |
| 2100 | 94 | -119 | -65\" | -4.9\" |
| 2200 | 163 | -265 | -145\" | -11\" |
| 2300 | 297 | -397 | -218\" | -16\" |
| 2400 | 520 | -503 | -276\" | -21\" |
| 2500 | 855 | -558 | -307\" | -23\" |
| 3000 | 3292 | -1004 | -551\" | -41\" |

## 28.21 Changes from version 2.05 to 2.05.01

Bug in new function [swe_orbit_max_min_true_distance()]{.fn} has been
fixed.

## 28.22 Changes from version 2.04 to 2.05

Starting with release 2.05, the special unit test system **setest**
designed and developed by Rüdiger Plantiko is used by the developers.
This improves the reliability of the code considerably and has led to
the discovery of multiple bugs and inconsistencies.

Note: **setest** is not to be confused with **swetest**, the test
command-line utility program.

Bug fixes and new features:

**1)** The **Fixed stars file [sefstars.txt]{.file}** was updated with new data
from the Simbad Database. Some errors in the file were fixed.

**2)** **Topocentric positions** of planets: The value of speed was not
very good. This problem was found by Igor \"TomCat\" Germanenko in March
2015. A more accurate calculation of speed from three positions has now
been implemented.

In addition, topocentric positions had an error \< 1 arcsec if the
function [swe_calc()]{.fn} was called without `SEFLG_SPEED`. This problem was
found by Bernd Müller and has now been fixed.

**3)** **Initial calls of the Swiss Ephemeris**: Some problems were
fixed which appeared when users did calculations without opening the
Swiss, i.e. without calling the function [swe_set_ephe_path]{.fn}().

**NOTE**: It is still strongly recommended to call this function in the
beginning of an application in order to make sure that the results are
always consistent.

**4)** **New function** [swe_get_orbital_elements()]{.fn} calculates
osculating Kepler elements and some other data for planets, Earth-Moon
barycentre, Moon, and asteroids. The program swetest has a new option
-orbel that displays these data.

New function [swe_orbit_max_min_true_distance()]{.fn} provides maximum,
minimum, and true distance of a planet, on the basis of its osculating
ellipse. The program swetest, when called with the option -fq, displays
a relative distance of a planet (0 is maximum distance, 1000 is minimum
distance).

5\) New house methods were added:

F - Carter poli-equatorial house system

D - Equal houses, where cusp 10 = MC

I - Sunshine

N - Equal houses, where cusp 1 = 0 Aries

L - Pullen SD (sinusoidal delta) = ex Neo-Porphyry

Q - Pullen SR (sinusoidal ratio)

S - Sripati

Note:

-   Sunshine houses require some special handling with the functions
    [swe_houses_armc()]{.fn} and [swe_house_pos()]{.fn}. Detailed instructions
    are given in the Programmer\'s Manual.

-   Until version 2.04, the function [swe_house_pos()]{.fn} has provided
    Placidus positions for the APC method. From version 2.05 on, it
    provides APC positions, but using a simplified method, namely the
    position relative to the house cusp and the house size. This is not
    really in agreement with the geometry of the house system.

-   The same simplified algorithm has been implemented for the following
    house methods:

Y APC, I Sunshine, L Pullen SD, Q Pullen SR, S Sripati

We hope to implement correct geometrical algorithms with time.

Minor bugfixes with houses:

-   APC houses had nan (not a number) values at geographic latitude 0.

-   APC houses had inaccurate MC/IC at geographic latitude 90.

-   Krusinski houses had wrong (opposite) house positions with function
    [swe_house_pos()]{.fn} at geographic latitude 0.0.

6\) Sidereal zodiac defined relative to UT or TT:

A problem found by Parashara Kumar with the ayanamsha functions: The
function [swe_get_ayanamsa()]{.fn} requires TT (ET), but some of the ayanamshas
were internally defined relative to UT. Resulting error in ayanamsha
were about 0.01 arcsec in 500 CE. The error for current dates is about
0.0001 arcsec.

The internal definitions of the ayanamshas has been changed and can be
based either on UT or on TT.

Nothing changes for the user, except with user-defined ayanamshas. The
`t0` used in [swe_set_sid_mode()]{.fn} is considered to be TT, except if the new
bit flag `SE_SIDBIT_USER_UT` (1024) is or\'ed to the parameter `sid_mode`.

**7)** **Ayanamshas:** Some ayanamshas were corrected:

-   The \"True Revati Ayanamsha\" (No. 28) (had the star at 0 Aries
    instead of 29°50\' Pisces.

-   The Huber Babylonian ayanamsha (No. 12) has been wrong for many
    years by 6 arc min. This error was caused by wrong information in a
    publication by R. Mercier. The correction was made according to
    Huber\'s original publication. More information is given in the
    General Documentation of the Swiss Ephemeris.

-   Ayanamsha having Galactic Centre at 0 Sagittarius (No. 17) has been
    changed to a \"true\" ayanamsha that has the GC always at 0 Sag.

In addition, the following ayanamshas have been added:

-   Galactic ayanamsha (Gil Brand) `SE_SIDM_GALCENT_RGBRAND`

-   Galactic alignment (Skydram/Mardyks) `SE_SIDM_GALALIGN_MARDYKS`

-   Galactic equator (IAU 1958) `SE_SIDM_GALEQU_IAU1958`

-   Galactic equator true/modern `SE_SIDM_GALEQU_TRUE`

-   Galactic equator in middle of Mula `SE_SIDM_GALEQU_MULA`

-   True Mula ayanamsha (Chandra Hari) `SE_SIDM_TRUE_MULA`

-   Galactic centre middle Mula (Wilhelm) `SE_SIDM_GALCENT_MULA_WILHELM`

-   Aryabhata 522 `SE_SIDM_ARYABHATA_522`

-   Babylonian Britton `SE_SIDM_BABYL_BRITTON`

More information about these ayanamshas is given in the General
Documentation of the Swiss Ephemeris.

**8)** **\_TRUE\_ ayanamshas algorithm** (True Chitra, True Revati, True
Pushya, True Mula, Galactic/Gil Brand, Galactic/Wilhelm) always keep the
intended longitude, with or without the following iflags: `SEFLG_TRUEPOS`,
`SEFLG_NOABERR`, `SEFLG_NOGDEFL`.

So far, the True Chitra ayanamsha had Spica/Chitra at 180° exactly if
the *apparent* position of the star was calculated, however not if the
*true* position (without aberration/light deflection) was calculated.
However, some people may find it more natural if the star's true
position is exactly at 180°.

9\) Occultation function [swe_lun_occult_when_loc()]{.fn}:

-   Function did not correctly detect daytime occurrence with partial
    occultations (a rare phenomenon).

-   Some rare occultation events were missed by the function.

As a result of the changes three are very small changes in the timings
of the events.

-   Occultation of fixed stars have provided four contacts instead of
    two. Now there are only two contacts.

**10) Magnitudes for Venus and Mercury** have been improved according to
Hilten 2005.

The Swiss Ephemeris now provides the same magnitudes as JPL\'s Horizons
System.

**11) Heliacal functions**: A few bugs discovered by Victor Reijs have
been fixed, which however did not become apparent very often.

**12) User-defined Delta T**: For archeoastronomy (as suggested by
Victor Reijs) a new function swe_set_delta_t\_userdef() was created that
allows the user to set a particular value for delta t.

**13) Function swe_nod_aps**(): a bug was fixed that occurred with
calculations for the EMB.

**14) New function swe_get_library_path**(): The function returns the
path in which the executable resides. If it is running with a DLL, then
returns the path of the DLL.

## 28.23 Changes from version 2.03 to 2.04

**The DLL of version 2.03 is not compatible with existing software.** In
all past versions, the function names in the DLL were "decorated" (i.e.
they had an initial '\_' and a final '\@99'). However, version 2.03 had
the function names "undecorated". This was a result of the removal of
the PASCAL keyword from the function declarations. Because of this, the
DLL was created with the \_\_cdecl calling convention whereas with the
PASCAL keyword it had been created with the \_\_stdcall calling
convention.

Since VBA requires \_\_stdcall, we return to \_\_stdcall and to
decorated function names.

The macro `PASCAL_CONV`, which had been misleading, was renamed as
`CALL_CONV`.

## 28.24 Changes from version 2.02.01 to 2.03

This is a minor release, mainly for those who wish a thread-safe Swiss
Ephemeris. It was implemented according to the suggestions made by
Rüdiger Plantico and Skylendar. Any errors might be Dieter Koch's fault.
On our Linux system, at least, it seems to work.

However, it seems that that we cannot build a thread-safe DLL inhouse at
the moment. If a group member could provide a thread-safe DLL, that
could be added to the Swiss Ephemeris download area.

Other changes:

FAR, PASCAL, and EXP16 macros in function declarations were removed.

Minor bug fixes:

-   [swe_calc_ut()]{.fn}: With some nonsensical SEFLG\_ combinations, such as a
    combination of several ephemeris flags, slightly inconsistent
    results were returned.

-   swe_calc(planet) with `SEFLG_JPLEPH`: If the function was called with
    a JD beyond the ephemeris range, then a subsequent call of
    swe_calc(`SE_SUN`) for a valid JD would have provided wrong result.
    This was a very old bug, found by Anner van Hardenbroek.

Note, other issues that have been discussed recently or even longer ago
had to be postponed.

## 28.25 Changes from version 2.02 to 2.02.01

-   For better backward-compatibility with 2.0x, the behavior of the old
    Delta T function [swe_deltat()]{.fn} has been modified as follows:

[swe_deltat()]{.fn} assumes

`SEFLG_JPLEPH`, if a JPL file is open;

`SEFLG_SWIEPH`, otherwise.

Usually, this modification does not result in values different from
those provided by former versions SE 2.00 and 2.01.

Note, `SEFLG_MOSEPH` is never assumed by [swe_deltat()]{.fn}. For consistent
handling of ephemeris-dependent Delta T, please use the new Delta T
function [swe_deltat_ex()]{.fn}. Or if you understand the lunar tidal
acceleration problem, you can use [swe_set_tid_acc()]{.fn} to define the value
you want.

-   With version 2.02, software that does not use [swe_set_ephe_path()]{.fn} or
    [swe_set_jpl_file()]{.fn} to initialize the Swiss Ephemeris may fail to
    calculate topocentric planets with [swe_calc()]{.fn} or [swe_calc_ut()]{.fn}
    (return value `ERR`). Version 2.02.01 is more tolerant again.

-   Ayanamshas `TRUE_REVATI`, `TRUE_PUSHYA` now also work if not fixed stars
    file is found in the ephemeris path. With `TRUE_CHITRA`, this has been
    the case for longer.

-   Bug fixed: since version 2.00, the sidereal modes `TRUE_CHITRA`,
    `TRUE_REVATI`, `TRUE_PUSHYA` provided wrong latitude and speed for the
    Sun.

Thanks to Thomas Mack for some contributions to this release.

## 28.26 Changes from version 2.01 to 2.02

Many thanks to all who have contributed bug reports, in particular
Thomas Mack, Bernd Müller, and Anner van Hardenbroek.

Swiss Ephemeris 2.02 contains the following updates:

-   A bug was fixed in sidereal time functions before 1850 and
    after 2050. The bug was a side effect of some other bug fix in
    Version 2.01. The error was smaller than 5 arc min for the whole
    time range of the ephemeris.

The bug also resulted in errors of similar size in azimuth calculations
before 1850 and after 2050.

Moreover, the bug resulted in errors of a few milliarcseconds in
topocentric planetary positions before 1850 and after 2050.

In addition, the timings of risings, settings, and local eclipses may be
slightly affected, again only before 1850 and after 2050.

-   A bug was fixed that sometimes resulted in a program crash when
    function calls with different ephemeris flags (`SEFLG_JPLEPH`,
    `SEFLG_SWIEPH`, and `SEFLG_MOSEPH`) were made in sequence.

-   Delta T functions:

-   New function swe_deltat_ex(`tjd_ut`, `ephe_flag`, `serr`), where `ephe_flag`
    is one of the following:

`SEFLG_SWIEPH`, `SEFLG_JPLEPH`, `SEFLG_MOSEPH`, and `serr` the usual string for
error messages.

It is wise to use this new function instead of the old [swe_deltat()]{.fn},
especially if one uses more than one ephemeris or wants to compare
different ephemerides in UT.

Detailed explanations about this point are given further below in the
general remark concerning Swiss Ephemeris 2.02 and above in chap. 8 (on
Delta T functions).

-   The old function [swe_deltat()]{.fn} was slightly modified. It now assumes

`SEFLG_JPLEPH`, if a JPL file is open;

`SEFLG_SWIEPH`, if a Swiss Ephemeris sepl\* or semo\* file is found;

`SEFLG_MOSEPH` otherwise.

Usually, this modification does not result in values different from
those provided by former versions SE 2.00 and 2.01.

-   Ayanamsha functions:

-   New functions [swe_get_ayanamsa_ex()]{.fn}, [swe_get_ayanamsa_ex_ut()]{.fn} had to
    be introduced for similar reasons as [swe_deltat_ex()]{.fn}. However,
    differences are very small, especially for recent dates.

For detailed explanations about this point, see general remarks further
below.

-   The old function [swe_get_ayanamsa()]{.fn} was modified in a similar way as
    [swe_deltat()]{.fn}.

Usually, this modification does not result in different results.

-   Eclipse and occultation functions:

-   Searches for non-existing events looped through the whole ephemeris.

With version 2.02, an error is returned instead.

-   Simplified (less confusing) handling of search flag in functions
    [swe_sol_eclipse_when_glob()]{.fn} and [swe_lun_occult_when_glob()]{.fn} (of
    course backward compatible).

-   fixed bug: [swe_lun_occult_when_loc()]{.fn} has overlooked some eclipses in
    polar regions (bug introduced in Swiss Ephemeris 2.01)

-   `SEFLG_JPLHOR` also works in combination with `SEFLG_TOPOCTR`

swetest:

-   The parameter -at(pressure),(temperature) can also be used with
    calculation of risings and altitudes of planets.

-   Some rounding errors in output were corrected.

-   swemptab.c was renamed swemptab.h.

-   Small correction with `SEFLG_MOSEPH`: frame bias was not correctly
    handled so far. Planetary positions change by less than 0.01 arcsec,
    which is far less than the inaccuracy of the Moshier ephemeris.

A general remark concerning Swiss Ephemeris 2.02:

Since Swiss Ephemeris 2.0, which can handle a wide variety of JPL
ephemerides, old design deficiencies of some functions, in particular
[swe_deltat()]{.fn}, have become incommoding under certain circumstances.
Problems may (although need not) have occurred when the user called
[swe_calc_ut()]{.fn} or [swe_fixstar_ut()]{.fn} for the remote past or future or
compared planetary positions calculated with different ephemeris flags
(`SEFLG_SWIEPH`, `SEFLG_JPLEPH`, `SEFLG_MOSEPH`).

The problem is that the Delta T function actually needs to know what
ephemeris is being used but does not have an input parameter
`ephemeris_flag`. Since Swiss Ephemeris 2.00, the function [swe_deltat()]{.fn}
has therefore made a reasonable guess what kind of ephemeris was being
used, depending on the last call of the function [swe_set_ephe_path()]{.fn}.
However, such guesses are not necessarily always correct, and the
functions may have returned slightly inconsistent return values,
depending on previous calculations made by the user. Although the
resulting error will be always smaller than the inherent inaccuracy in
historical observations, the design of the function [swe_deltat()]{.fn} is
obviously inappropriate.

A similar problem exists for the function [swe_get_ayanamsa()]{.fn} although
the possible inconsistencies are very small.

To remedy these problems, Swiss Ephemeris 2.02 introduces new functions
for the calculation of Delta T and ayanamsha:

[swe_deltat_ex()]{.fn},\
[swe_get_ayanamsa_ex_ut()]{.fn}, and\
[swe_get_ayanamsa_ex()]{.fn}\
(The latter is independent of Delta T, however some ayanamshas like True
Chitrapaksha depend on a precise fixed star calculation, which requires
a solar ephemeris for annual aberration. Therefore, an ephemeris flag is
required.)

Of course, the old functions [swe_deltat()]{.fn}, [swe_get_ayanamsa()]{.fn}, and
[swe_get_ayanamsa_ut()]{.fn} are still supported and work without any problems
as long as the user uses only one ephemeris flag and calls the function
[swe_set_ephe_path()]{.fn} (as well [swe_set_jpl_file()]{.fn} if using `SEFLG_JPLEPH`)
before calculating Delta T and planetary positions. Nevertheless, it is
recommended to *use the new functions [swe_deltat_ex()]{.fn},
[swe_get_ayanamsa_ex()]{.fn}, and [swe_get_ayanamsa_ex_ut()]{.fn}* in future projects.

Also, please note that if you calculate planets using [swe_calc_ut()]{.fn}, and
stars using [swe_fixstar_ut()]{.fn}, you usually need not worry about Delta T
and can avoid any such complications.

## 28.27 Changes from version 2.00 to 2.01

Many thanks to those who reported bugs or made valuable suggestions. And
I apologize if I forgot to mention some name.

Note: Still unsolved is the problem with the lunar node with
`SEFLG_SWIEPH`, discovered recently by Mihai (I don\'t know his full
name).

-   <https://groups.yahoo.com/neo/groups/swisseph/conversations/topics/4829?reverse=1>
    (no longer exists)

This problem, which has existed \"forever\", is tricky and will take
more time to solve.

Improvements and updates:

-   Lunar tidal acceleration for DE431 was updated to -25.8
    arcsec/cty\^2.

IPN Progress Report 42-196, February 15, 2014, p. 15: W.M. Folkner &
alii, "The Planetary and Lunar Ephemerides DE430 and DE431".

-   leap seconds of 2012 and 2015 added. (Note, users can add future
    leap seconds themselves in file [seleapsec.txt]{.file}.

-   New values for Delta T until 2015, updated estimations for coming
    years.

-   #define `NO_JPL` was removed

-   True Pushya paksha ayanamsha added, according to PVR Narasimha Rao.

Fixes for bugs introduced with major release 2.0:

-   Topocentric speed of planets was buggy after 2050 and before 1850,
    which was particularly obvious with slow planets like Neptune or
    Pluto. (Thanks to Igor \"TomCat\" Germanenko for pointing out this
    bug.)

This was caused by the new (since 2.0) long-term algorithm for Sidereal
Time, which interfered with the function [swe_calc()]{.fn}.

-   Topocentric positions of the \*Moon\* after 2050 and before 1850 had
    an error of a few arc seconds, due to the same problem. With the Sun
    and the planets, the error was \< 0.01 arcsec.

-   Another small bug with topocentric positions was fixed that had
    existed since the first release of topocentric calculations,
    resulting in very small changes in position for the whole time range
    of the ephemeris.

Errors due to this bug were \< 0.3 arcsec for the Moon and \< 0.001\"
for other objects.

-   A small bug in the new long-term algorithm for Sidereal Time, which
    is used before 1850 and after 2050, was fixed. The error due to this
    bug was \< 0.1 degree for the whole ephemeris time range.

-   Since Version 2.0, [swe_set_tid_acc()]{.fn} did not work properly anymore,
    as a result of the new mechanism that chooses tidal acceleration
    depending on ephemeris. However, this function is not really needed
    anymore.

-   Sidereal modes `SE_SIDBIT_ECL_T0`, `SE_SIDBIT_SSY_PLANE` did not work
    correctly anymore with ayanamshas other than Fagan/Bradley.

-   Ephemeris time range was corrected for a few objects:

Chiron ephemeris range defined as 675 CE to 4650 CE.

Pholus ephemeris range defined as -2958 (2959 BCE) to 7309 CE.

Time range of interpolated lunar apside defined as -3000 (3001 BCE) to
3000 CE.

-   Suggestion by Thomas Mack, concerning 32-bit systems:

\"\... #define \_FILE_OFFSET_BITS 64

has to appear before(!) including the standard libraries. \... You then
can compile even on 32 bit systems without any need for workarounds.\"

Fixes for other bugs (all very old):

-   Function [swe_lun_eclipse_when_loc()]{.fn}: From now on, an eclipse is
    considered locally visible if the whole lunar disk is above the
    local geometric horizon. In former versions, the function has
    returned incorrect data if the eclipse ended after the rising of the
    upper and the rising of the lower limb of the moon or if it began
    between the setting of the lower and the setting of the upper limb
    of the moon.

-   The same applies for the function [swe_sol_eclipse_when_loc()]{.fn}, which
    had a similar problem.

-   Some solar and lunar eclipses were missing after the year 3000 CE.

The following functions were affected:

[swe_lun_eclipse_when()]{.fn}, [swe_sol_eclipse_when_glob()]{.fn},
[swe_sol_eclipse_when_loc()]{.fn}.

There was no such problem with the remote past, only with the remote
future.

-   Functions swe_lunar_occult_when_glob() and
    swe_lunar_occult_when_loc() were improved. A better handling of rare
    or impossible events was implemented, so that infinite loops are
    avoided. For usage of the function, see example in [swetest.c]{.file} and
    programmers docu. The flag `SE_ECL_ONE_TRY` must be used, and the
    return value checked, unless you are really sure that events do
    occur.

-   [swe_nod_aps()]{.fn} now understands `iflag` & `SEFLG_RADIANS`

-   In swetest, are rounding bug in degrees, minutes, seconds fixed.

180.0000000000000 could have been printed as \"179°59\'59.1000\".

## 28.28 Changes from version 1.80 to 2.00

This is a major release which makes the Swiss Ephemeris fully compatible
with JPL Ephemeris DE430/DE431.

A considerable number of functions were updated. That should not be a
problem for existing applications. However, the following notes must be
made:

1.  New ephemeris files sepl\*.se1 and semo\*.se1 were created from
    DE431, covering the time range from 11 Aug. -12999 Jul. (= 4 May
    -12999 Greg.) to 7 Jan. 16800. For consistent ephemerides, **users
    are advised to use either old sepl\* and semo\* files (based on
    DE406) or new files (based on DE431) but not mix old and new ones
    together**. The internal handling of old and new files is not 100%
    identical (because of 3. below).

2.  Because the time range of DE431 is a lot greater than that of DE406,
    better algorithms had to be implemented for objects not contained in
    JPL ephemerides (mean lunar node and apogee). Also, sidereal time
    and the equation of time had to be updated in order to give sensible
    results for the whole time range. The results may slightly deviate
    from former versions of the Swiss Ephemeris, even for epochs inside
    the time range of the old ephemeris.

3.  Until version 1.80, the Swiss Ephemeris ignored the fact that the
    different JPL ephemerides have a different inherent value of the
    tidal acceleration of the Moon. Calculations of Delta T must be
    adjusted to this value in order to get best results for the remote
    past, especially for ancient observations of the Moon and eclipses.
    Version 2.0 might result in slightly different values for Delta T
    when compared with older versions of the Swiss Ephemeris. The
    correct tidal acceleration is automatically set in the functions
    [swe_set_ephe_path()]{.fn} and [swe_set_jpl_file()]{.fn}, depending on the
    available lunar ephemeris. It can also be set using the function
    [swe_set_tid_acc()]{.fn}. Users who work with different ephemerides at the
    same time, must be aware of this issue. The default value is that of
    DE430.

New functionality and improvements:

-   Former versions of the Swiss Ephemeris were able to exactly
    reproduce ephemerides of the Astronomical Almanac. The new version
    also supports apparent position as given by the JPL Horizons web
    interface (<http://ssd.jpl.nasa.gov/horizons.cgi>). Please read the
    chapter 2.4.5.i in this file above.

-   [swe_sidtime()]{.fn} was improved so that it give sensible results for the
    whole time range of DE431.

-   [swe_time_equ()]{.fn} was improved so that it give sensible results for the
    whole time range of DE431.

-   New functions [swe_lmt_to_lat()]{.fn} and [swe_lat_to_lmt()]{.fn} were added. They
    convert local mean time into local apparent time and reverse.

-   New function [swe_lun_eclipse_when_loc()]{.fn} provides lunar eclipses that
    are observable at a given geographic position.

-   New ayanamsha `SE_SID_TRUE_CITRA` (= 27, "true chitrapaksha
    ayanamsha"). The star Spica is always exactly at 180°.

-   New ayanamsha `SE_SIDM_TRUE_REVATI` (= 28), with the star Revati (zeta
    Piscium) always exactly at 0°.

Bug fixes:

-   [swetest.c]{.file}, line 556: `geopos[10]`, array size was too small in
    former versions

-   [swetest.c]{.file}, option -t\[time\] was buggy

-   a minor bugfix in [swe_heliacal_ut()]{.fn}: in some cases, the morning last
    of the Moon was not found if visibility was bad and the geographic
    latitude was beyond 50N/S.

-   unused function swi_str_concat() was removed.

    **Resulting differences from former versions**

These differences are explained by the fact that the Swiss Ephemeris is
now based on JPL Ephemeris DE431, whereas before release 2.00 it was
based on DE406. The differences are listed above in Ch. 2.1.1.3, see
paragraph on "Comparison of JPL ephemerides DE406 (1998) with DE431
(2013)".

## 28.29 Changes from version 1.79 to 1.80

-   Security update: improved some places in code where buffer overflow
    could occur (thanks to Paul Elliott)

-   APC house system

-   New function [swe_house_name()]{.fn}, returns name of house method

-   Two new ayanamshas: Suryasiddhanta Revati (359'50 polar longitude)
    and Citra (180° polar longitude)

-   Bug fix in swehel.c, handling of age of observer (thanks to Victor
    Reijs).

-   Bug fix in [swe_lun_occult_when_loc()]{.fn}: correct handling of starting
    date (thanks to Olivier Beltrami)

## 28.30 Changes from version 1.78 to 1.79

-   Improved precision in eclipse calculations: 2^nd^ and 3^rd^ contact
    with solar eclipses, penumbral and partial phases with lunar
    eclipses.

-   Bug fix in function [swe_sol_eclipse_when_loc()]{.fn}.If the local maximum
    eclipse occurs at sunset or sunrise, `tret[0]` now gives the moment
    when the lower limb of the Sun touches the horizon. This was not
    correctly implemented in former versions

-   Several changes to C code that had caused compiler warnings (as
    proposed by Torsten Förtsch).

-   Bug fix in Perl functions swe_house() etc. These functions had
    crashed with a segmentation violation if called with the house
    parameter 'G'.

-   Bug fix in Perl function [swe_utc_to_jd()]{.fn}, where `gregflag` had been
    read from the 4^th^ instead of the 6^th^ parameter.

-   Bug fix in Perl functions to do with date conversion. The default
    mechanism for `gregflag` was buggy.

-   For Hindu astrologers, some more ayanamshas were added that are
    related to Suryasiddhanta and Aryabhata and are of historical
    interest.

## 28.31 Changes from version 1.77 to 1.78

-   precession is now calculated according to Vondrák, Capitaine, and
    Wallace 2011.

-   Delta t for current years updated.

-   new function: [swe_rise_trans_true_hor()]{.fn} for risings and settings at
    a local horizon with known height.

-   functions [swe_sol_eclipse_when_loc()]{.fn}, [swe_lun_occult_when_loc()]{.fn}:
    return values `tret[5]` and `tret[6]` (sunrise and sunset times)
    added, which had been 0 so far.

-   function [swe_lun_eclipse_how()]{.fn}: return values `attr[4-6]` added
    (azimuth and apparent and true altitude of moon).

-   **Attention** with [swe_sol_eclipse_how()]{.fn}: return value `attr[4]` is
    azimuth, now measured from south, in agreement with the function
    [swe_azalt()]{.fn} and [swe_azalt_rev()]{.fn}.

-   minor bug fix in [swe_rise_trans()]{.fn}: twilight calculation returned
    invalid times at high geographic latitudes.

-   minor bug fix: when calling [swe_calc()]{.fn} 1. with `SEFLG_MOSEPH`, 2. with
    `SEFLG_SWIEPH`, 3. again with `SEFLG_MOSEPH`, the result of 1. and 3.
    were slightly different. Now they agree.

-   minor bug fix in [swe_houses()]{.fn}: With house methods H (Horizon), X
    (Meridian), M (Morinus), and geographic latitudes beyond the polar
    circle, the ascendant was wrong at times. The ascendant always has
    to be on the eastern part of the horizon.

    **Resulting differences from older versions**

Former versions of the Swiss Ephemeris had used the precession model by
Capitaine, Wallace, and Chapront of 2003 for the time range -5500 until
9500 and the precession model Laskar 1986 for epochs outside this time
range. (Since planetary ephemerides were restricted to -5400 to +5400,
Laskar precession is only relevant for calculations of fixed stars.)

Version 1.78 calculates precession and ecliptic obliquity according to
Vondrák, Capitaine, and Wallace, "New precession expressions, valid for
long time intervals", A&A 534, A22 (2011), which is good for +- 200
millennia.

This change has almost no ramifications for historical epochs. Planetary
positions and the obliquity of the ecliptic change by less than an arc
minute in 5400 BCE. However, for research concerning the prehistoric
cave paintings (Lascaux, Altamira, etc., some of which may represent
celestial constellations), fixed star positions are required for 15000
BCE or even earlier (the Chauvet cave was painted in 33000 BCE). Such
calculations are now possible using the Swiss Ephemeris version 1.78 or
higher. However, the Sun, Moon, and the planets remain restricted to the
time range 5400 BCE to 5400 CE.

[Differences (in arc sec) in precession (v. 1.78 -- v. 1.77, test star
was Aldebaran)]{.ul}

Only differences between -5500 and +9500 are differences Vondrák -- P03.
Those outside this time range are actually differences Vondrák -- Laskar
1986.

| Year | Difference |
|------|----------|
| -20000 | -26716\" |
| -15000 | -2691\" |
| -10000 | -256\" |
| -5000 | -3.95352\" |
| -4000 | -9.77940\" |
| -3000 | -7.00524\" |
| -2000 | -3.40524\" |
| -1000 | -1.23732\" |
| 0 | -0.33948\" |
| 1000 | -0.05400\" |
| 1800 | -0.00108\" |
| 1900 | -0.00036\" |
| 2000 | 0.00000\" |
| 2100 | -0.00036\" |
| 2200 | -0.00072\" |
| 3000 | 0.03528\" |
| 4000 | 0.59904\" |
| 5000 | 2.90160\" |
| 10000 | 77\" |
| 15000 | 228\" |
| 19000 | 2839\" |
| 20000 | 5218\" |

[Differences (in arc sec) in ecliptic obliquity:]{.ul}

| Year | Difference |
|------|------------|
| -20000 | 11074.43664\" |
| -15000 | 3321.50652\" |
| -10000 | 632.60532\" |
| -5000 | -33.42636\" |
| 0 | 0.01008\" |
| 1000 | 0.00972\" |
| 2000 | 0.00000\" |
| 3000 | -0.01008\" |
| 4000 | -0.05868\" |
| 10000 | -72.91980\" |
| 15000 | -772.91712\" |
| 20000 | -3521.23488" |

## 28.32 Changes from version 1.76 to 1.77

-   Delta T:

-   Current values were updated.

-   File sedeltat.txt understands doubles.

-   For the period before 1633, the new formulae by Espenak and
    Meeus (2006) are used. These formulae were derived from Morrison &
    Stephenson (2004), as used by the Swiss Ephemeris until version
    1.76.02.

-   The tidal acceleration of the moon contained in LE405/6 was
    corrected according to Chapront/Chapront-Touzé/Francou A&A 387
    (2002), p. 705.

Fixed stars:

-   There was an error in the handling of the proper motion in RA. The
    values given in fixstars.cat, which are taken from the Simbad
    database (Hipparcos), are referred to a great circle and include a
    factor of cos(d0).

-   There is a new fixed stars file [sefstars.txt]{.file}. The parameters are now
    identical to those in the Simbad database, which makes it much
    easier to add new star data to the file. If the program function
    [swe_fixstar()]{.fn} does not find [sefstars.txt]{.file}, it will try the old fixed
    stars file fixstars.cat and will handle it correctly.

-   Fixed stars data were updated, some errors corrected.

-   Search string for a star ignores white spaces.

    Other changes:

-   New function [swe_utc_time_zone()]{.fn}, converts local civil time to UTC
    and UTC to local civil time. Note, the function has no knowledge
    about time zones. The Swiss Ephemeris still does not provide the
    time zone for a given place and time.

-   swecl.c: [swe_rise_trans()]{.fn} has two new minor features:
    `SE_BIT_FIXED_DISC_SIZE` and `SE_BIT_DISC_BOTTOM` (thanks to Olivier
    Beltrami)

-   minor bug fix in swemmoon.c, Moshier\'s lunar ephemeris (thanks to
    Bhanu Pinnamaneni)

-   solar and lunar eclipse functions provide additional data:

    `attr[8]` magnitude, `attr[9]` saros series number, `attr[10]` saros
    series member number

    **Resulting differences from older versions**

[Differences in ΔT, SE 1.77 -- SE 1.76]{.ul}

| Year | Difference in seconds (new - old) |  |
|----------|---------------------------------|---------------|
| -3000 | 3 |  |
| -2000 | 2 |  |
| -1100 | 1 |  |
| -1001 | 29 |  |
| -900 | -45 |  |
| -800 | -57 |  |
| -700 | -696 | (is a maximum!) |
| -500 | -14 |  |
| until -200 | 3 \> diff \> -25 |  |
| until 100 | 3 \> diff \> -15 |  |
| until 500 | 3 \> diff \> -03 |  |
| until 1600 | 4 \> diff \> -16 |  |
| until 1630 | 1 \> diff \> -30 |  |
| until 1700 | 0.1 | \| diff \| |
| until 1900 | 0.01 |  |
| until 2100 | 0.001 |  |

The differences for --1000 to +1630 are explained as follows:

Espenak & Meeus ignore Morrison & Stephenson\'s values for -700 and
-600, whereas the former Swiss Ephemeris versions used them. For -500 to
+1600 Espenak & Meeus use polynomials whereas the former Swiss Ephemeris
versions used a linear interpolation between Morrison / Stephenson\'s
tabulated values.

## 28.33 Changes from version 1.75 to 1.76

New features:

-   Functions for the calculation of heliacal risings and related
    phenomena, s. chap. 6.15-6.17.

-   Functions for conversion between UTC and JD (TT/UT1), s. chap. 7.2
    and 7.3.

-   File sedeltat.txt allows the user to update Delta T himself
    regularly, s. chap. 8.3

-   Function [swe_rise_trans()]{.fn}: twilight calculations (civil, nautical,
    and astronomical) added

-   Function [swe_version()]{.fn} returns version number of Swiss Ephemeris.

-   Swiss Ephemeris for Perl programmers using XSUB

Other updates:

-   Delta T updated (-2009).

Minor bug fixes:

-   [swe_house_pos()]{.fn}: minor bug with Alcabitius houses fixed

-   [swe_sol_eclipse_when_glob()]{.fn}: totality times for eclipses jd2456776
    and jd2879654 fixed (`tret[4]`, `tret[5]`)

## 28.34 Changes from version 1.74 to version 1.75

-   The Swiss Ephemeris is now able to read ephemeris files of JPL
    ephemerides DE200 DE421. If JPL will not change the file structure
    in future releases, the Swiss Ephemeris will be able to read them,
    as well.

-   Function [swe_fixstar()]{.fn} (and [swe_fixstar_ut()]{.fn}) was made slightly more
    efficient.

-   Function [swe_gauquelin_sector()]{.fn} was extended.

-   Minor bug fixes.

## 28.35 Changes from version 1.73 to version 1.74

The Swiss Ephemeris is made available under a dual licensing system:

a)  GNU public license version 2 or later;

b)  Swiss Ephemeris Professional License.

For more details, see at the beginning of this file and at the beginning
of every source code file.

Minor bug fixes:

-   Bug in swe_fixstars_mag() fixed.

-   Bug in [swe_nod_aps()]{.fn} fixed. With retrograde asteroids (20461
    Dioretsa, 65407 2002RP120), the calculation of perihelion and
    aphelion was not correct.

-   The ephemeris of asteroid 65407 2002RP120 was updated. It had been
    wrong before 17 June 2008.

## 28.36 Changes from version 1.72 to version 1.73

New features:

-   Whole Sign houses implemented (W)

-   [swe_house_pos()]{.fn} now also handles Alcabitius house method

-   function swe_fixstars_mag() provides fixed stars magnitudes

## 28.37 Changes from version 1.71 to version 1.72

-   Delta T values for recent years were updated

-   Delta T calculation before 1600 was updated to Morrison/Stephenson
    2004..

-   New function [swe_refrac_extended()]{.fn}, in cooperation with
    archeoastronomer Victor Reijs.

This function allows correct calculation of refraction for altitudes
above sea \> 0, where the ideal horizon and planets that are visible may
have a negative height.

-   Minor bugs in [swe_lun_occult_when_glob()]{.fn} and [swe_lun_eclipse_how()]{.fn}
    were fixed.

[Differences in ΔT, SE 1.72 -- SE 1.71]{.ul}

| Year | Difference in seconds (new - old) |
|-----|---------------------------------|
| -3000 | -4127 |
| -2000 | -2130 |
| -1000 | -760 |
| 0 | -20 |
| 1000 | -30 |
| 1600 | 10 |
| 1619 | 0.5 |
| 1620 | 0 |

## 28.38 Changes from version 1.70.03 to version 1.71

In September 2006, Pluto was introduced to the minor planet catalogue
and given the catalogue number 134340.

The numerical integrator we use to generate minor planet ephemerides
would crash with 134340 Pluto, because Pluto is one of those planets
whose gravitational perturbations are used for the numerical
integration. Instead of fixing the numerical integrator for this special
case, we changed the Swiss Ephemeris functions in such a way that they
treat minor planet 134340 Pluto (`ipl`=`SE_AST_OFFSET`+134340) as our main
body Pluto (`ipl`=`SE_PLUTO`=9). This also results in a slightly better
precision for 134340 Pluto.

Swiss Ephemeris versions prior to 1.71 are not able to do any
calculations for minor planet number 134340.

## 28.39 Changes from version 1.70.02 to version 1.70.03

Bug fixed (in swecl.c: swi_bias()): This bug sometimes resulted in a
crash, if the DLL was used and the `SEFLG_SPEED` was not set. It seems
that the error happened only with the DLL and did not appear, when the
Swiss Ephemeris C code was directly linked to the application.

Code to do with (#define `NO_MOSHIER`) was removed.

## 28.40 Changes from version 1.70.01 to version 1.70.02

Bug fixed in speed calculation for interpolated lunar apsides. With
ephemeris positions close to 0 Aries, speed calculations were completely
wrong. E.g. swetest -pc -bj3670817.276275689 (speed = 1448042° !)

Thanks, once more, to Thomas Mack, for testing the software so well.

## 28.41 Changes from version 1.70.00 to version 1.70.01

Bug fixed in speed calculation for interpolated lunar apsides. Bug could
result in program crashes if the speed flag was set.

## 28.42 Changes from version 1.67 to version 1.70

Update of algorithms to IAU standard recommendations:

All relevant IAU resolutions up to 2005 have been implemented. These
include:

-   the \"frame bias\" rotation from the JPL reference system ICRS to
    J2000. The correction of position \~= 0.0068 arc sec in right
    ascension.

-   the precession model P03 (Capitaine/Wallace/Chapront 2003). The
    correction in longitude is smaller than 1 arc second from 1000 B.C.
    on.

-   the nutation model IAU2000B (can be switched to IAU2000A)

-   corrections to epsilon

-   corrections to sidereal time

-   fixed stars input data can be \"J2000\" or \"ICRS\"

-   fixed stars conversion FK5 -\> J2000, where required

-   fixed stars data file was updated with newer data

-   constants in sweph.h updated

For more info, see the documentation swisseph3.pdf, Appendices C and D.

New features:

-   Ephemerides of \"interpolated lunar apogee and perigee\", as
    published by Dieter Koch in 2000 (swetest -pcg).

For more info, see the documentation swisseph3.pdf, section "The Interpolated or Natural Apogee and Perigee".

-   House system according to Bogdan Krusinski (character 'U').

For more info, see the documentation swisseph3.pdf, section "Krusinski/Pisa/Goelzer system".

Bug fixes:

-   Calculation of magnitude was wrong with asteroid numbers \< 10000
    (10-nov-05)

    **Resulting differences from older versions:**

With version 1.70, the standard algorithms recommended by the IAU
resolutions up to 2005 were implemented. The following calculations have
been added or changed with Swiss Ephemeris version 1.70:

-   \"Frame Bias\" transformation from ICRS to J2000;

-   Nutation IAU 2000B (could be switched to 2000A by the user);

-   Precession model P03 (Capitaine/Wallace/Chapront 2003), including
    improvements in ecliptic obliquity and sidereal time that were
    achieved by this model.

The differences between the old and new planetary positions in ecliptic
longitude (arc seconds) are:

| Year | New - Old |
|-----|---------|
| 2000 | -0.00108 |
| 1995 | 0.02448 |
| 1980 | 0.05868 |
| 1970 | 0.10224 |
| 1950 | 0.15768 |
| 1900 | 0.30852 |
| 1800 | 0.58428 |
| 1799 | -0.04644 |
| 1700 | -0.07524 |
| 1500 | -0.12636 |
| 1000 | -0.25344 |
| 0 | -0.53316 |
| -1000 | -0.85824 |
| -2000 | -1.40796 |
| -3000 | -3.33684 |
| -4000 | -10.64808 |
| -5000 | -32.68944 |
| -5400 | -49.15188 |

The discontinuity of the curve between 1800 and 1799 is explained by the
fact that old versions of the Swiss Ephemeris used different precession
models for different time ranges: the model IAU 1976 by Lieske for
1800-2200, and the precession model by Williams 1994 outside that time
range.

**Note**: Precession model P03 is said to be accurate to 0.00005 arc
second for CE 1000-3000.

The differences between version 1.70 and older versions for the future
are as follows:

| Year | Difference |
|----|----------|
| 2000 | -0.00108 |
| 2010 | -0.01620 |
| 2050 | -0.14004 |
| 2100 | -0.29448 |
| 2200 | -0.61452 |
| 2201 | 0.05940 |
| 3000 | 0.27252 |
| 4000 | 0.48708 |
| 5000 | 0.47592 |
| 5400 | 0.40032 |

The discontinuity in 2200 has the same explanation as the one in 1800.

[Jyotish / sidereal ephemerides]{.ul}

The ephemeris changes by a constant value of about +0.3 arc second. This
is because all our ayanamshas have the start epoch 1900, for which epoch
precession was corrected by the same amount.

[Fictitious planets / bodies from the orbital elements file
[seorbel.txt]{.file}]{.ul}

There are changes of several 0.1 arcsec, depending on the epoch of the
orbital elements and the correction of precession as can be seen in the
tables above.

[The differences for ecliptic obliquity in arc seconds (new - old)
are:]{.ul}

| Year | Difference |
|-----|----------|
| 5400 | -1.71468 |
| 5000 | -1.25244 |
| 4000 | -0.63612 |
| 3000 | -0.31788 |
| 2100 | -0.06336 |
| 2000 | -0.04212 |
| 1900 | -0.02016 |
| 1800 | 0.01296 |
| 1700 | 0.04032 |
| 1600 | 0.06696 |
| 1500 | 0.09432 |
| 1000 | 0.22716 |
| 0 | 0.51444 |
| -1000 | 1.07064 |
| -2000 | 2.62908 |
| -3000 | 6.68016 |
| -4000 | 15.73272 |
| -5000 | 33.54480 |
| -5400 | 44.22924 |

[The differences for sidereal time in seconds (new - old) are:]{.ul}

| Year | Difference |
|-----|----------|
| 5400 | -2.544 |
| 5000 | -1.461 |
| 4000 | -0.122 |
| 3000 | 0.126 |
| 2100 | 0.019 |
| 2000 | 0.001 |
| 1900 | 0.019 |
| 1000 | 0.126 |
| 0 | -0.122 |
| -500 | -0.594 |
| -1000 | -1.461 |
| -2000 | -5.029 |
| -3000 | -12.355 |
| -4000 | -25.330 |
| -5000 | -46.175 |
| -5400 | -57.273 |

## 28.43 Changes from version 1.66 to version 1.67

Delta-T updated with new measured values for the years 2003 and 2004,
and better estimates for 2005 and 2006.

Bug fixed #define `SE_NFICT_ELEM` 15

## 28.44 Changes from version 1.65 to version 1.66

New features:

House system according to Morinus (system 'M').

## 28.45 Changes from version 1.64.01 to version 1.65.00

-   'long' variables were changed to 'INT32' for 64-bit compilers.

## 28.46 Changes from version 1.64 to version 1.64.01

-   Bug fixed in [swe_fixstar()]{.fn}. Declinations between --1° and 0° were
    wrongly taken as positive.

Thanks to John Smith, Serbia, who found this bug.

-   Several minor bug fixes and cosmetic code improvements suggested by
    Thomas Mack, Germany.

[swetest.c]{.file}: options --po and --pn work now.

Sweph.c: speed of mean node and mean lunar apogee were wrong in rare
cases, near 0 Aries.

## 28.47 Changes from version 1.63 to version 1.64

New features:

1.  Gauquelin sectors:

-   [swe_houses()]{.fn} etc. can be called with house system character 'G' to
    calculate Gauquelin sector boundaries.

-   [swe_house_pos()]{.fn} can be called with house system 'G' to calculate
    sector positions of planets.

-   [swe_gauquelin_sector()]{.fn} is new and calculates Gauquelin sector
    positions with three methods: without ecl. latitude, with ecl.
    latitude, from rising and setting.

2.  Waldemath Black Moon elements have been added in [seorbel.txt]{.file} (with
    thanks to Graham Dawson).

3.  Occultations of the planets and fixed stars by the moon

-   [swe_lun_occult_when_loc()]{.fn} calculates occultations for a given
    geographic location

-   [swe_lun_occult_when_glob()]{.fn} calculates occultations globally

4.  Minor bug fixes in [swe_fixstar()]{.fn} (Cartesian coordinates), solar
    eclipse functions, [swe_rise_trans()]{.fn}

5.  sweclips.c integrated into [swetest.c]{.file}. Swetest now also calculates
    eclipses, occultations, risings and settings.

6.  new Delta T algorithms

[Differences in ΔT, SE 1.64 -- SE 1.63]{.ul}

| Year | Difference in seconds (new - old) |
|-----|---------------------------------|
| -3000 | 2900 |
| 0 | 1200 |
| 1600 | 29 |
| 1619 | 60 |
| 1620 | -0.6 |
| 1700 | -0.4 |
| 1800 | -0.1 |
| 1900 | -0.02 |
| 1940 | -0.001 |
| 1950 | 0 |
| 2000 | 0 |
| 2020 | 2 |
| 2100 | 23 |
| 3000 | -400 |

In 1620, where the ΔT table of the Astronomical Almanac starts, there
was a discontinuity of a whole minute in the old algorithms. This has
been fixed with SE 1.64.

The smaller differences for the period 1620-1955 are due to a correction
in the tidal acceleration of the Moon, which now has the same value as
is also used by JPL for their T calculations.

## 28.48 Changes from version 1.62 to version 1.63

New features:

The option --house was added to [swetest.c]{.file} so that [swetest.exe]{.file} can now be
used to compute complete horoscopes in textual mode.

Bug fix: a minor bug in function swe_co_trans was fixed. It never had an
effect.

## 28.49 Changes from version 1.61.03 to version 1.62

New features:

1.  Elements for hypothetical bodies that move around the Earth (e.g.
    Selena/White Moon) can be added to the file [seorbel.txt]{.file}.

2.  The software will be able to read asteroid files > 55535.

Bug fixes:

1.  error in geocentric planetary descending nodes fixed

```{=html}
<!-- -->
```
3.  [swe_calc()]{.fn} now allows hypothetical planets beyond `SE_FICT_OFFSET` +
    15

4.  position of hypothetical planets slightly corrected (\< 0.01 arc
    second)

## 28.50 Changes from version 1.61 to 1.61.01

New features:

1.  swe_houses and swe_houses_armc now supports the Alcabitus house
    system. The function [swe_house_pos()]{.fn} does not yet, because we wanted
    to release quickly on user request.

## 28.51 Changes from version 1.60 to 1.61

New features:

1.  Function [swe_rise_trans()]{.fn}: Risings and settings also for disc center
    and without refraction

```{=html}
<!-- -->
```
5.  "topocentric" house system added to [swe_houses()]{.fn} and other
    house-related functions

6.  Hypothetical planets ([seorbel.txt]{.file}), orbital elements with t terms
    are possible now (e.g. for Vulcan according to L.H. Weston)

## 28.52 Changes from version 1.51 to 1.60

New features:

1.  Universal time functions [swe_calc_ut()]{.fn}, [swe_fixstar_ut()]{.fn}, etc.

```{=html}
<!-- -->
```
7.  Planetary nodes, perihelia, aphelia, focal points.

8.  Risings, settings, and meridian transits of the Moon, planets,
    asteroids, and stars.

9.  Horizontal coordinates (azimuth and altitude).

10. Refraction.

11. User-definable orbital elements.

12. Asteroid names can be updated by user.

13. Hitherto missing \"Personal Sensitive Points\" according to M.
    Munkasey.

Minor bug fixes:

-   **Astrometric lunar positions** (not relevant for astrology;
    swe_calc(`tjd`, `SE_MOON`, `SEFLG_NOABERR`)) had a maximum error of about
    20 arc sec).

-   **Topocentric lunar positions** (not relevant for common astrology):
    the ellipsoid shape of the Earth was not correctly implemented. This
    resulted in an error of 2 - 3 arc seconds. The new precision is
    0.2 - 0.3 arc seconds, corresponding to about 500 m in geographic
    location. This is also the precision that Nasa\'s Horizon system
    provides for the topocentric moon. The planets are much better, of
    course.

-   **Solar eclipse functions***:* The correction of the topocentric
    moon and another small bug fix lead to slightly different results of
    the solar eclipse functions. The improvement is within a few time
    seconds.

## 28.53 Changes from version 1.50 to 1.51

Minor bug fixes:

-   J2000 coordinates for the lunar node and osculating apogee
    corrected. This bug did not affect ordinary computations like
    ecliptical or equatorial positions.

-   minor bugs in [swetest.c]{.file} corrected

-   sweclips.exe recompiled

-   trace DLLs recompiled

-   some VB5 declarations corrected

## 28.54 Changes from version 1.40 to 1.50

New: SIDEREAL planetary and house position.

The fixed star file fixstars.cat has been improved and enlarged by
Valentin Abramov, Tartu, Estonia.

Stars have been ordered by constellation. Many names and alternative
spellings have been added.

Minor bug fix in solar eclipse functions, sometimes relevant in
border-line cases annular/total, partial/total.

J2000 coordinates for the lunar nodes were redefined: In versions before
1.50, the J2000 lunar nodes were the intersection points of the lunar
orbit with the ecliptic of 2000. From 1.50 on, they are defined as the
intersection points with the ecliptic of date, referred to the
coordinate system of the ecliptic of J2000.

## 28.55 Changes from version 1.31 to 1.40

New: Function for several planetary phenomena added

Bug fix in swe_sol_ecl_when_glob(). The time for maximum eclipse at
local apparent noon (`tret[1]`) was sometimes wrong. When called from
VB5, the program crashed.

## 28.56 Changes from version 1.30 to 1.31

New: Eclipse functions added.

Minor bug fix: with previous versions, the function
[swe_get_planet_name()]{.fn} got the name wrong, if it was an asteroid name and
consisted of two or more words (e.g. Van Gogh)

## 28.57 Changes from version 1.27 to 1.30

The time range of the Swiss Ephemeris has been extended by numerical
integration. The Swiss Ephemeris now covers the period **2 Jan 5401
BCE** to **31 Dec 5399 CE**. To use the extended time range, the
appropriate ephemeris files must be downloaded.

In the JPL mode and the Moshier mode the time range remains unchanged at
3000 BCE to 3000 CE.

**IMPORTANT**

Chiron's ephemeris is now restricted to the time range **650 CE -- 4650
CE**; for explanations, see swisseph3.pdf.

Outside this time range, Swiss Ephemeris returns an error code and a
position value 0. You must handle this situation in your application.
There is a similar restriction with Pholus (as with some other
asteroids).

## 28.58 Changes from version 1.26 to 1.27

The environment variable `SE_EPHE_PATH` is now always overriding the call
to [swe_set_ephe_path()]{.fn} if it is set and contains a value.

Both the environment variable and the function argument can now contain
a list of directory names where the ephemeris files are looked for.
Before this release, they could contain only a single directory name.

## 28.59 Changes from version 1.25 to 1.26

-   The asteroid subdirectory ephe/asteroid has been split into
    directories ast0, ast1,\... with 1000 asteroid files per directory.

-   source code is included with the distribution under the new
    licensing model

-   the Placalc compatibility API (swepcalc.h) is now documented

-   There is a new function to compute the equation of time
    [swe_time_equ()]{.fn}.

-   Improvements of ephemerides:

-   ATTENTION: Ephemeris of **16 Psyche** has been wrong so far ! By a
    mysterious mistake it has been identical to 3 Juno.

-   Ephemerides of Ceres, Pallas, Vesta, Juno, Chiron and Pholus have
    been reintegrated, with more recent orbital elements and parameters
    (e.g. asteroid masses) that are more appropriate to Bowells database
    of minor planets elements. The differences are small, though.

-   Note that the [CHIRON](#Hlk478116834) ephemeris should not be used
    before **700 A.D.**

-   Minor bug fix in computation of topocentric planet positions.
    Nutation has not been correctly considered in observer's position.
    This has led to an error of 1 milliarcsec with the planets and 0.1"
    with the moon.

-   We have inactivated the coordinate transformation from **IERS** to
    **FK5**, because there is still no generally accepted algorithm.
    This results in a difference of a few milliarcsec from former
    releases.

## 28.60 Changes from version 1.22 to 1.23

-   The topocentric flag now also works with the fixed stars. (The
    effect of diurnal aberration is a few 0.1 arc second.)

-   Bug fix: The return position of [swe_cotrans_sp()]{.fn} has been 0, when
    the input distance was 0.

-   About 140 asteroids are on the CD.

## 28.61 Changes from version 1.21 to 1.22

-   Asteroid ephemerides have been moved to the ephe\\asteroid.

-   The DLL has been modified in such a way that it can find them there.

-   All asteroids with catalogue number below 90 are on the CD and a few
    additional ones.

## 28.62 Changes from version 1.20 to 1.21

Sample program and function declarations for Delphi
1.0 added.

## 28.63 Changes from version 1.11 to 1.20

New:

-   A flag bit `SEFLG_TOPOCTR` allows to compute topocentric planet
    positions. Before calling [swe_calc()]{.fn}, call
    [swe_set_topo](#Hlk477841944).

-   [swe_house_pos](#Hlk477862955) for computation of the house
    position of a given planet. See description in swisseph3.pdf, chapter
    "Kinds of positions". A bug has been fixed
    that has sometimes turned up, when the JPL ephemeris was closed. (An
    error in memory allocation and freeing.)

-   Bug fix: [swe_cotrans()]{.fn} did not work in former versions.

## 28.64 Changes from version 1.10 to 1.11

No bug fix, but two minor improvements:

-   A change of the ephemeris bits in parameter `iflag` of function
    [swe_calc()]{.fn} usually forces an implicit [swe_close()]{.fn} operation. Inside
    a loop, e.g. for drawing a graphical ephemeris, this can slow down a
    program. Before this release, two calls with `iflag` = 0 and `iflag` =
    `SEFLG_SWIEPH` where considered different, though in fact the same
    ephemeris is used. Now these two calls are considered identical, and
    [swe_close()]{.fn} is not performed implicitly.\
    For calls with the pseudo-planet-number `ipl` = `SE_ECL_NUT`, whose
    result does not depend on the chosen ephemeris, the ephemeris bits
    are ignored completely and [swe_close()]{.fn} is never performed
    implicitly.

-   In former versions, calls of the Moshier ephemeris with speed and
    without speed flag have returned a very small difference in position
    (0.01 arc second). The reason was that, for precise speed,
    [swe_calc()]{.fn} had to do an additional iteration in the light-time
    calculation. The two calls now return identical position data.

## 28.65 Changes from version 1.04 to 1.10

-   A bug has been fixed that sometimes occurred in [swe_calc()]{.fn} when the
    user changed `iflag` between calls, e.g. the speed flag. The first
    call for a planet which had been previously computed for the same
    time, but a different `iflag`, could return incorrect results, if Sun,
    Moon or Earth had been computed for a different time in between
    these two calls.

-   More asteroids have been added in this release.

## 28.66 Changes from Version 1.03 to 1.04

-   A bug has been fixed that has sometimes lead to a floating point
    exception when the speed flag was not specified and an unusual
    sequence of planets was called.

-   Additional asteroid files have been included.

**Attention**: Use these files only with the new DLL. Previous versions
cannot deal with more than one additional asteroid besides the main
asteroids. This error did not appear so far, because only 433 Eros was
on our CD-ROM.

## 28.67 Changes from Version 1.02 to 1.03

-   [swe_fixstar()]{.fn} has a better implementation for the search of a
    specific star. If a number is given, the non-comment lines in the
    file fixstars.cat are now counted from 1; they were counted from
    zero in earlier releases.

-   [swe_fixstar()]{.fn} now also computes heliocentric and barycentric fixed
    stars positions. Former versions Swiss Ephemeris always returned
    geocentric positions, even if the heliocentric or the barycentric
    flag bit was set.

-   The Galactic Center has been included in fixstars.cat.

-   Two small bugs were fixed in the implementation of the barycentric
    Sun and planets. Under unusual conditions, e.g. if the caller
    switched from JPL to Swiss Ephemeris or vice-versa, an error of an
    arc second appeared with the barycentric sun and 0.001 arc sec with
    the barycentric planets. However, this did not touch normal
    geocentric computations.

-   Some VB declarations in swedecl.txt contained errors and have been
    fixed. The VB sample has been extended to show fixed star and house
    calculation. This fix is only in 1.03 releases from 29-oct-97 or
    later, not in the two 1.03 CDROMs we burned on 28-oct-97.

## 28.68 Changes from Version 1.01 to 1.02

-   The function [swe_houses()]{.fn} has been changed.

-   A new function [swe_houses_armc()]{.fn} has been added which can be used
    when a sidereal time (`armc`) is given but no actual date is known,
    e.g. for Composite charts.

-   The body numbers of the hypothetical bodies have been changed.

-   The development environment for the DLL and the sample programs have
    been changed from Watcom 10.5 to Microsoft Visual C++ (5.0 and 1.5).
    This was necessary because the Watcom compiler created LIB files
    which were not compatible with Microsoft C. The LIB files created by
    Visual C however are compatible with Watcom.

## 28.69 Changes from Version 1.00 to 1.01

### 28.69.1 Sidereal time

The computation of the sidereal time is now much easier. The obliquity
and nutation are now computed inside the function. The structure of the
function [swe_sidtime()]{.fn} has been changed as follows:

/\* sidereal time \*/

```
double swe_sidtime(double tjd_ut); /* Julian day number, UT */
```

The old functions [swe_sidtime0()]{.fn} has been kept for backward
compatibility.

### 28.69.2 Houses

The calculation of houses has been simplified as well. Moreover, the
Vertex has been added.

The version **1.01** structure of [swe_houses()]{.fn} is:

```
int swe_houses(
  double tjd_ut, /* Julian day number, UT */
  double geolat, /* geographic latitude, in degrees */
  double geolon, /* geographic longitude, in degrees */
  char hsys, /* house method, one of the letters PKRCAV */
  double *asc, /* address for ascendant */
  double *mc, /* address for mc */
  double *armc, /* address for armc */
  double *vertex, /* address for vertex */
  double *cusps); /* address for 13 doubles: 1 empty + 12 houses */
```

**Note** also, that the indices of the cusps have changed:

-   `cusp[0]` = 0 (before: `cusp[0]` = house 1)
-   `cusp[1]` = house 1 (before: `cusp[1]` = house 2)
-   `cusp[2]` = house 2 (etc.)

etc.

### 28.69.3 Ecliptic obliquity and nutation

The new pseudo-body `SE_ECL_NUT` replaces the two separate pseudo-bodies
`SE_ECLIPTIC` and `SE_NUTATION` in the function [swe_calc()]{.fn}.

# 29 What is not contained in SE?

There are some important limits in regard to what you can expect from an
ephemeris module. We do not tell you:

-   how to draw a chart;

-   which glyphs to use;

-   when a planet is stationary;

-   how to compute universal time from local civil time, i.e. what
    timezone a place is located in;

-   how to compute progressions, solar returns, composite charts,
    transit times and a lot more;

-   what the different calendars (Julian, Gregorian \...) mean and when
    they apply.

# 30 Index

| Flag | Body, point |
|----------------------|-----------------------|
| [DEFAULT EPHEMERIS FLAG](#Hlk477833574) | [ADDITIONAL ASTEROIDS](#additional-asteroids-comets-interstellar-objects) |
| [EPHEMERIS FLAGS](#ephemeris-flags) | [FICTITIOUS PLANETS](#fictitious-planets) |
| [FLAG BITS](#the-use-of-flag-bits) | [FIND A NAME](#Hlk477834622) |
| [SPEED FLAG](#speed-flag) | [HOW TO COMPUTE](#Hlk477829414) |
| | [SPECIAL BODY SE_ECL_NUT](#Hlk477832844) |
| | [URANIAN PLANETS](#Hlk477832209) |

| Position | What is ... | How to ... |
|-------------------------|-----------------|----------------------------------------|
| [ASTROMETRIC](#astrometric-positions) | [AYANAMSHA](#swe_get_ayanamsa_ex_ut-swe_get_ayanamsa_ex-swe_get_ayanamsa_ut-and-swe_get_ayanamsa) | [CHANGE THE TIDAL ACCELERATION](#swe_set_tid_acc-swe_get_tid_acc) |
| [BARYCENTRIC](#barycentric-positions) | [DYNAMICAL TIME](#Hlk477831317) | [COMPUTE SIDEREAL COMPOSITE HOUSE CUSPS](#Hlk477862421) |
| [EQUATORIAL](#Hlk477833734) | [EPHEMERIS TIME](#Hlk477830987) | [COMPUTE THE COMPOSITE ECLIPTIC OBLIQUITY](#Hlk477862144) |
| [HELIOCENTRIC](#heliocentric-positions) | [EQUATION OF TIME](#Hlk477840429) | [DRAW THE ECLIPSE PATH](#Hlk477837327) |
| [J2000](#j2000-positions-icrs-positions-and-positions-referred-to-other-equinoxes) | [JULIAN DAY](#Hlk477330118) | [GET OBLIQUITY AND NUTATION](#obliquity-and-nutation) |
| [POSITION AND SPEED](#position-and-speed-double-xx6) | [UNIVERSAL TIME](#Hlk477330492) | [GET THE UMBRA/PENUMBRA LIMITS](#Hlk477837444) |
| [RADIANS/DEGREES](#Hlk477833841) | [VERTEX/ANTIVERTEX](#Hlk477861184) | [SEARCH FOR A STAR](#Hlk477835264) |
| [SIDEREAL](#sidereal-positions) | | [SWITCH THE COORDINATE SYSTEMS](#coordinate-systems-degrees-and-radians) |
| [TOPOCENTRIC](#topocentric-positions) | | [SWITCH TRUE/MEAN EQUINOX OF DATE](#true-or-mean-equinox-of-date) |
| [TRUE GEOMETRICAL POSITION](#Hlk477834072) | | [USE SEVERAL SETTINGS AT THE SAME TIME](#contexts-several-independent-states-since-3.01.00) |
| [TRUE/APPARENT](#true-or-apparent-positions) | | |
| [X, Y, Z](#Hlk477833826) | | |

| Variables | Errors |
|---------|-----------------------------------|
| [ARMC](#Hlk477864589) | [ASTEROIDS](#Hlk477863570) |
| [ASCMC\[\...\]](#Hlk477862569) | [AVOIDING KOCH HOUSES](#Hlk477864373) |
| [ATPRESS](#Hlk477328180) | [EPHEMERIS PATH LENGTH](#Hlk477864058) |
| [ATTEMP](#Hlk477328191) | [ERRORS AND RETURN VALUES](#error-handling-and-return-values) |
| [AYAN_T0](#Hlk477842217) | [FATAL ERROR](#Hlk477831866) |
| [CUSPS\[\...\]](#Hlk477862529) | [HOUSE CUSPS BEYOND THE POLAR CIRCLE](#Hlk477864194) |
| [EPS](#obliquity-and-nutation) | [KOCH HOUSES LIMITATIONS](#Hlk477864273) |
| [GREGFLAG](#Hlk477329877) | [SPEEDS OF THE FIXED STARS](#Hlk477863706) |
| [HSYS](#Hlk477862719) | |
| [IFLAG](#options-chosen-by-flag-bits-long-iflag) | |
| [IPL](#bodies-int-ipl) | |
| [METHOD](#Hlk477836150) | |
| [RSMI](#Hlk477328165) | |
| [SID_MODE](#Hlk477842160) | |
| [STAR](#Hlk477835149) | |

| No. | Function | Description |
|---|-------------------------|------------------------------------------------------------|---|---|
| 1 | [swe_azalt](#Hlk477329169) | computes the horizontal coordinates (azimuth and altitude) |
| 2 | [swe_azalt_rev](#Hlk477329516) | computes either ecliptical or equatorial coordinates from azimuth and true altitude |
| 3 | [swe_calc](#Hlk477320293) | computes the positions of planets, asteroids, lunar nodes and apogees |
| 4 | [swe_calc_ut](#Hlk477830210) | modified version of swe_calc |
| 5 | [swe_close](#Hlk477844023) | releases most resources used by the Swiss Ephemeris |
| 6 | [swe_cotrans](#Hlk478111295) | coordinate transformation, from ecliptic to equator or vice-versa |
| 7 | [swe_cotrans_sp](#Hlk478111388) | coordinate transformation of position and speed, from ecliptic to equator or vice-versa |
| 8 | [swe_date_conversion](#Hlk477331070) | computes a Julian day from year, month, day, time and checks whether a date is legal |
| 9 | [swe_degnorm](#Hlk478111399) | normalization of any degree number to the range 0 \... 360 |
| 10 | [swe_deltat](#Hlk477840778) | computes the difference between Universal Time (UT, GMT) and Ephemeris time |
| 11 | [swe_fixstar](#Hlk477325176) | computes fixed stars |
| 12 | [swe_fixstar_ut](#Hlk477325162) | modified version of swe_fixstar |
| 13 | [swe_get_ayanamsa](#Hlk477856443) | computes the [ayanamsha](#swe_get_ayanamsa_ex_ut-swe_get_ayanamsa_ex-swe_get_ayanamsa_ut-and-swe_get_ayanamsa) | | |
| 14 | [swe_get_ayanamsa_ut](#Hlk477856452) | modified version of swe_get_ayanamsa |
| 15 | [swe_get_planet_name](#Hlk477324852) | finds a planetary or asteroid name by given number |
| 16 | [swe_get_tid_acc](#Hlk477840792) | gets the tidal acceleration |
| 17 | [swe_heliacal_ut](#Hlk477862955) | compute heliacal risings etc. of a planet or star |
| 18 | [swe_house_pos](#Hlk477862955) | compute the house position of a given body for a given ARMC |
| 19 | [swe_houses](#Hlk477861239) | calculates houses for a given date and geographic position |
| 20 | [swe_houses_armc](#Hlk477861854) | computes houses from ARMC (e.g. with the composite horoscope which has no date) |
| 21 | [swe_houses_ex](#Hlk477861861) | the same as [swe_houses()]{.fn}. Has a parameter, which can be used, if sidereal house positions are wanted |
| 22 | [swe_jdet_to_utc](#Hlk477329697) | converts JD (ET/TT) to UTC |
| 23 | [swe_jdut1_to_utc](#Hlk477329697) | converts JD (UT1) to UTC |
| 24 | [swe_julday](#Hlk477329697) | conversion from day, month, year, time to Julian date |
| 25 | [swe_lat_to_lmt](#Hlk477326863) | converts local apparent time (LAT) to local mean time (LMT) |
| 26 | [swe_lmt_to_lat](#Hlk477326863) | converts local mean time (LMT) to local apparent time (LAT) |
| 27 | [swe_lun_eclipse_how](#Hlk477326863) | computes the attributes of a lunar eclipse at a given time |
| 28 | [swe_lun_eclipse_when](#Hlk477326807) | finds the next lunar eclipse |
| 29 | [swe_lun_eclipse_when_loc](#Hlk477326807) | finds the next lunar eclipse observable from a geographic location |
| 30 | [swe_nod_aps](#Hlk477325759) | computes planetary nodes and apsides: perihelia, aphelia, second focal points of the orbital ellipses |
| 31 | [swe_nod_aps_ut](#Hlk477325741) | modified version of swe_nod_aps |
| 32 | [swe_pheno](#Hlk477329016) | computes phase, phase angle, elongation, apparent diameter, apparent magnitude |
| 33 | [swe_pheno_ut](#Hlk477328995) | modified version of swe_pheno |
| 34 | [swe_refrac](#Hlk477329626) | the true/apparent altitude conversion |
| 35 | [swe_refrac_extended](#Hlk477329626) | the true/apparent altitude conversion |
| 36 | [swe_revjul](#Hlk477839146) | conversion from Julian date to day, month, year, time |
| 37 | [swe_rise_trans](#Hlk477327296) | computes the times of rising, setting and meridian transits |
| 38 | [swe_rise_trans_true_hor](#Hlk477327296) | computes the times of rising, setting and meridian transits relative to true horizon |
| 39 | [swe_set_ephe_path](#Hlk477843944) | set application's own ephemeris path |
| 40 | [swe_set_jpl_file](#Hlk477844051) | sets JPL ephemeris directory path |
| 41 | [swe_set_sid_mode](#Hlk477842044) | specifies the [sidereal modes](#Hlk477860745)                       | |
| 42 | [swe_set_tid_acc](#Hlk477840801) | sets tidal acceleration used in [swe_deltat()]{.fn} |
| 43 | [swe_set_topo](#Hlk477841944) | sets what geographic position is to be used before topocentric planet positions for a certain birth place can be computed |
| 44 | [swe_sidtime](#Hlk477864660) | returns sidereal time on Julian day |
| 45 | [swe_sidtime0](#Hlk477864667) | returns sidereal time on Julian day, obliquity and nutation |
| 46 | [swe_sol_eclipse_how](#Hlk477326421) | calculates the solar eclipse attributes for a given geographic position and time |
| 47 | [swe_sol_eclipse_when_glob](#Hlk477326215) | finds the next solar eclipse globally |
| 48 | [swe_sol_eclipse_when_loc](#Hlk477326105) | finds the next solar eclipse for a given geographic position |
| 49 | [swe_sol_eclipse_where](#Hlk477326645) | finds out the geographic position where an eclipse is central or maximal |
| 50 | [swe_time_equ](#Hlk477330339) | returns the difference between local apparent and local mean time |
| 51 | [swe_utc_time_zone](#Hlk477330339) | converts UTC int time zone time |
| 52 | [swe_version](#Hlk477330339) | returns the version of the Swiss Ephemeris |
| 53 | [swe_vis_limit_mag](#Hlk477330339) | calculates the magnitude for an object to be visible |

| PlaCalc function | Description |
|----------------|------------------------------------------------------|
| [swe_csnorm](#Hlk478111710) | normalize argument into interval \[0..DEG360\] |
| [swe_cs2degstr](#Hlk478112081) | centiseconds -\> degrees string |
| [swe_cs2lonlatstr](#Hlk478112074) | centiseconds -\> longitude or latitude string |
| [swe_cs2timestr](#Hlk478112061) | centiseconds -\> time string |
| [swe_csroundsec](#Hlk478111937) | round second, but at 29.5959 always down |
| [swe_d2l](#Hlk478111943) | double to long with rounding, no overflow check |
| [swe_day_of_week](#Hlk478111951) | day of week Monday = 0, \... Sunday = 6 |
| [swe_difcs2n](#Hlk478111918) | distance in centisecs `p1` -- p2 normalized to \[-180..180\] |
| [swe_difcsn](#Hlk478111870) | distance in centisecs `p1` -- p2 normalized to \[0..360\] |
| [swe_difdeg2n](#Hlk478111928) | distance in degrees |
| [swe_difdegn](#Hlk478111884) | distance in degrees |

# 31 Appendix

## 31.1 The file seorbel.txt

The file [seorbel.txt]{.file} (folder ephe/optional of the distribution,
see 3.2.3) contains the orbital elements of the fictitious planets, one
set per line. The beginning of the file:

```
    # Orbital elements of fictitious planets
    # update 11-nov-2026
    #
    # This file is part of the Swiss Ephemeris, from Version 1.52 on.
    #
    # Warning! These planets do not exist!
    #
    # The user can add his or her own elements.
    # 960 is the maximum number of fictitious planets.
    #
    # The elements order is as follows:
    # 1. epoch of elements (Julian day)
    # 2. equinox (Julian day or "J1900" or "B1950" or "J2000" or "JDATE")
    # 3. mean anomaly at epoch
    # 4. semi-axis
    # 5. eccentricity
    # 6. argument of perihelion (ang. distance of perihelion from node)
    # 7. ascending node
    # 8. inclination
    # 9. name of planet
    #
    # use '#' for comments
    # to compute a body with swe_calc(), use planet number 
    # ipl = SE_FICT_OFFSET_1 + number_of_elements_set,
    # e.g. number of Kronos is ipl = 39 + 4 = 43
    #
    # Witte/Sieggruen planets, refined by James Neely
J1900, J1900, 163.7409, 40.99837, 0.00460, 171.4333, 129.8325, 1.0833, Cupido   # 1
J1900, J1900,  27.6496, 50.66744, 0.00245, 148.1796, 161.3339, 1.0500, Hades    # 2
J1900, J1900, 165.1232, 59.21436, 0.00120, 299.0440,   0.0000, 0.0000, Zeus     # 3
J1900, J1900, 169.0193, 64.81690, 0.00305, 208.8801,   0.0000, 0.0000, Kronos   # 4
J1900, J1900, 138.0533, 70.29949, 0.00000,   0.0000,   0.0000, 0.0000, Apollon  # 5
J1900, J1900, 351.3350, 73.62765, 0.00000,   0.0000,   0.0000, 0.0000, Admetos  # 6
J1900, J1900,  55.8983, 77.25568, 0.00000,   0.0000,   0.0000, 0.0000, Vulcanus # 7
J1900, J1900, 165.5163, 83.66907, 0.00000,   0.0000,   0.0000, 0.0000, Poseidon # 8
    #
    # Isis-Transpluto; elements from "Die Sterne" 3/1952, p. 70ff. 
    # Strubell does not give an equinox. The unusual equinox year 1945 was chosen
    # in order to reproduce the printed ephemeris of Isis by ASTRON-Verlag, Hamburg,
    # Germany 1988, as precisely as possible. 
    # The epoch, according to Strubell, is 1772.76. 
    # 1772 is a leap year! The fraction is counted from 1 Jan. 1772.
2368547.66, 2431456.5, 0.0, 77.775, 0.3, 0.7, 0, 0, Isis-Transpluto             # 9
    # Nibiru, elements from Christian Woeltge, Hannover
1856113.380954, 1856113.380954, 0.0, 234.8921, 0.981092, 103.966, -44.567, 158.708, Nibiru # 10
    # Harrington, elements from Astronomical Journal 96(4), Oct. 1988 
2374696.5, J2000, 0.0, 101.2, 0.411, 208.5, 275.4, 32.4, Harrington             # 11
    # according to W.G. Hoyt, "Planets X and Pluto", Tucson 1980, p. 63 
2395662.5, 2395662.5, 34.05, 36.15, 0.10761, 284.75, 0, 0, Leverrier (Neptune)  # 12
2395662.5, 2395662.5, 24.28, 37.25, 0.12062, 299.11, 0, 0, Adams (Neptune)      # 13
2425977.5, 2425977.5, 281, 43.0, 0.202, 204.9, 0, 0, Lowell (Pluto)             # 14
2425977.5, 2425977.5, 48.95, 55.1, 0.31, 280.1, 100, 15, Pickering (Pluto)      # 15
# intramercurian hypothetical Vulcan acc. to L.H. Weston
J1900,JDATE, 252.8987988 + 707550.7341 * T, 0.13744, 0.019, 322.212069+1670.056*T, 47.787931-1670.056*T, 7.5, Vulcan # 16
# Selena/White Moon
J2000,JDATE, 242.2205555 + 5143.5418158 * T, 0.05280098949, 0.0, 0.0, 0.0, 0.0, Selena/White Moon, geo # 17
```

All orbital elements except epoch and equinox may have T terms, where:

T = (`tjd` -- epoch) / 36525.

(See, e.g., Vulcan, the second last elements set (not the "Uranian"
Vulcanus but the intramercurian hypothetical planet Vulcan).) "T \* T",
"T2", "T3" are also allowed.

The equinox can either be entered as a Julian day or as "J1900" or
"B1950" or "J2000" or, if the equinox of date is required, as "JDATE".
If you use T terms, note that precession has to be taken into account
with JDATE, whereas it has to be neglected with fixed equinoxes.

No T term is required with the mean anomaly, i.e. for the speed of the
body, because our software can compute it from the body's semi-axis and
gravity. However, a mean anomaly T term had to be added with Vulcan
because its speed is not in agreement with the laws of physics. In such
cases, the software takes the speed given in the elements and does not
compute it internally.

The software also accepts orbital elements for fictitious bodies that
move about the Earth. As an example, study the last elements set in the
excerpt of [seorbel.txt]{.file} above. After the name of the body, ", geo" is
added to indicate that it is a geocentric orbit (cf. Selena/White Moon
above).

**End of swephprg3.pdf**

