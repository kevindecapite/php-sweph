<?php
/**
 * Stub for arginfo in PHP 8.
 *
 * @generate-function-entries
 * @generate-legacy-arginfo
 */

/**
 * @param float $tjd_et
 * @param int $ipl
 * @param int $iflag
 * @return array
 */
function swe_calc(float $tjd_et, int $ipl, int $iflag): array {}

/**
 * @param float $tjd_ut
 * @param int $ipl
 * @param int $iflag
 * @return array
 */
function swe_calc_ut(float $tjd_et, int $ipl, int $iflag): array {}

/**
 * @param float $tjd_et
 * @param int $ipl
 * @param int $iplctr
 * @param int $iflag
 * @return array
 */
function swe_calc_pctr(float $tjd_et, int $ipl, int $iplctr, int $iflag): array {}

/**
 * @param float $x2cross
 * @param float $jd_et
 * @param int $iflag
 * @return array
 */
function swe_solcross(float $x2cross, float $jd_et, int $iflag): array {}

/**
 * @param float $x2cross
 * @param float $jd_ut
 * @param int $iflag
 * @return array
 */
function swe_solcross_ut(float $x2cross, float $jd_ut, int $iflag): array {}

/**
 * @param float $x2cross
 * @param float $jd_et
 * @param int $iflag
 * @return array
 */
function swe_mooncross(float $x2cross, float $jd_et, int $iflag): array {}

/**
 * @param float $x2cross
 * @param float $jd_ut
 * @param int $iflag
 * @return array
 */
function swe_mooncross_ut(float $x2cross, float $jd_ut, int $iflag): array {}

/**
 * @param float $jd_et
 * @param int $iflag
 * @return array
 */
function swe_mooncross_node(float $jd_et, int $iflag): array {}

/**
 * @param float $jd_ut
 * @param int $iflag
 * @return array
 */
function swe_mooncross_node_ut(float $jd_ut, int $iflag): array {}

/**
 * @param int $ipl
 * @param float $x2cross
 * @param float $jd_et
 * @param int $iflag
 * @param int $dir
 * @return array
 */
function swe_helio_cross(int $ipl, float $x2cross, float $jd_et, int $iflag, int $dir): array {}

/**
 * @param int $ipl
 * @param float $x2cross
 * @param float $jd_ut
 * @param int $iflag
 * @param int $dir
 * @return array
 */
function swe_helio_cross_ut(int $ipl, float $x2cross, float $jd_ut, int $iflag, int $dir): array {}

/**
 * @param string $star
 * @param float $tjd_et
 * @param int $iflag
 * @return array
 */
function swe_fixstar(string $star, float $tjd_et, int $iflag): array {}

/**
 * @param string $star
 * @param float $tjd_et
 * @param int $iflag
 * @return array
 */
function swe_fixstar2(string $star, float $tjd_et, int $iflag): array {}

/**
 * @param string $star
 * @param float $tjd_ut
 * @param int $iflag
 * @return array
 */
function swe_fixstar_ut(string $star, float $tjd_ut, int $iflag): array {}

/**
 * @param string $star
 * @param float $tjd_ut
 * @param int $iflag
 * @return array
 */
function swe_fixstar2_ut(string $star, float $tjd_ut, int $iflag): array {}

/**
 * @param string $star
 * @return array
 */
function swe_fixstar_mag(string $star): array {}

/**
 * @param string $star
 * @return array
 */
function swe_fixstar2_mag(string $star): array {}

/**
 * @return void
 */
function swe_close(): void {}

/**
 * @param string|null $path
 * @return void
 */
function swe_set_ephe_path(?string $path = null): void {}

/**
 * @param string $fname
 * @return void
 */
function swe_set_jpl_file(string $fname): void {}

/**
 * @param int $ipl
 * @return string
 */
function swe_get_planet_name(int $ipl): string {}

/**
 * @param float $geolon
 * @param float $geolat
 * @param float $geoalt
 * @return void
 */
function swe_set_topo(float $geolon, float $geolat, float $geoalt): void {}

/**
 * @param int $sid_mode
 * @param float $t0
 * @param float $ayan_t0
 * @return void
 */
function swe_set_sid_mode(int $sid_mode, float $t0, float $ayan_t0): void {}

/**
 * @param float $tjd_et
 * @return float
 */
function swe_get_ayanamsa(float $tjd_et): float {}

/**
 * @param float $tjd_et
 * @param int $iflag
 * @return array
 */
function swe_get_ayanamsa_ex(float $tjd_et, int $iflag): array {}

/**
 * @param float $tjd_ut
 * @return float
 */
function swe_get_ayanamsa_ut(float $tjd_ut): float {}

/**
 * @param float $tjd_ut
 * @param int $iflag
 * @return array
 */
function swe_get_ayanamsa_ex_ut(float $tjd_ut, int $iflag): array {}

/**
 * @param int $isidmode
 * @return string
 */
function swe_get_ayanamsa_name(int $isidmode): string {}

/**
 * @return string
 */
function swe_version(): string {}

/**
 * @return int
 */
function swe_get_denum(): int {}

/**
 * @return string
 */
function swe_get_library_path(): string {}

/**
 * @param int $ifno
 * @return array|null
 */
function swe_get_current_file_data(int $ifno): ?array {}

/**
 * @param int $year
 * @param int $month
 * @param int $day
 * @param float $hour
 * @param string $cal_flag
 * @return float|null
 */
function swe_date_conversion(int $year, int $month, int $day, float $hour, string $cal_flag): ?float {}

/**
 * @param int $year
 * @param int $month
 * @param int $day
 * @param float $hour
 * @param int|null $gregflag
 * @return float
 */
function swe_julday(int $year, int $month, int $day, float $hour, ?int $gregflag = 1): float {}

/**
 * @param float $jd
 * @param int|null $gregflag
 * @return array
 */
function swe_revjul(float $jd, ?int $gregflag = 1): array {}

/**
 * @param float $tjd_et
 * @param int $gregflag
 * @return array
 */
function swe_jdet_to_utc(float $tjd_et, int $gregflag): array {}

/**
 * @param float $tjd_ut
 * @param int $gregflag
 * @return array
 */
function swe_jdut1_to_utc(float $tjd_ut, int $gregflag): array {}

/**
 * @param int $year
 * @param int $month
 * @param int $day
 * @param int $hour
 * @param int $min
 * @param float $dsec
 * @param int $gregflag
 * @return array
 */
function swe_utc_to_jd(int $year, int $month, int $day, int $hour, int $min, float $dsec, int $gregflag): array {}

/**
 * @param int $year
 * @param int $month
 * @param int $day
 * @param int $hour
 * @param int $min
 * @param float $dsec
 * @param float $d_timezone
 * @return array
 */
function swe_utc_time_zone(
    int $year,
    int $month,
    int $day,
    int $hour,
    int $min,
    float $dsec,
    float $d_timezone
): array {}

/**
 * @param float $tjd_ut
 * @param float $geolat
 * @param float $geolon
 * @param string $hsys
 * @return array|null
 */
function swe_houses(float $tjd_ut, float $geolat, float $geolon, string $hsys): ?array {}

/**
 * @param float $tjd_ut
 * @param int $iflag
 * @param float $geolat
 * @param float $geolon
 * @param string $hsys
 * @return array|null
 */
function swe_houses_ex(float $tjd_ut, int $iflag, float $geolat, float $geolon, string $hsys): ?array {}

/**
 * @param float $tjd_ut
 * @param int $iflag
 * @param float $geolat
 * @param float $geolon
 * @param string $hsys
 * @return array|null
 */
function swe_houses_ex2(float $tjd_ut, int $iflag, float $geolat, float $geolon, string $hsys): ?array {}

/**
 * @param float $armc
 * @param float $geolat
 * @param float $eps
 * @param string $hsys
 * @return array|null
 */
function swe_houses_armc(float $armc, float $geolat, float $eps, string $hsys): ?array {}

/**
 * @param float $armc
 * @param float $geolat
 * @param float $eps
 * @param string $hsys
 * @return array|null
 */
function swe_houses_armc_ex2(float $armc, float $geolat, float $eps, string $hsys): ?array {}

/**
 * @param float $armc
 * @param float $geolat
 * @param float $eps
 * @param string $hsys
 * @param float $xpin0
 * @param float $xpin1
 * @return float|string|null
 */
function swe_house_pos(
    float $armc,
    float $geolat,
    float $eps,
    string $hsys,
    float $xpin0,
    float $xpin1
): float|string|null {}

/**
 * @param string $hsys
 * @return string|null
 */
function swe_house_name(string $hsys): ?string {}

/**
 * @param float $tjd_ut
 * @param int $ipl
 * @param string $starname
 * @param int $iflag
 * @param int $imeth
 * @param float $geolon
 * @param float $geolat
 * @param float $geoalt
 * @param float $atpress
 * @param float $attemp
 * @return array
 */
function swe_gauquelin_sector(
    float $tjd_ut,
    int $ipl,
    string $starname,
    int $iflag,
    int $imeth,
    float $geolon,
    float $geolat,
    float $geoalt,
    float $atpress,
    float $attemp
): array {}

/**
 * @param float $tjd_ut
 * @param int $iflag
 * @return array
 */
function swe_sol_eclipse_where(float $tjd_ut, int $iflag): array {}

/**
 * @param float $tjd_ut
 * @param int $ipl
 * @param string $star
 * @param int $iflag
 * @return array
 */
function swe_lun_occult_where(float $tjd_ut, int $ipl, string $star, int $iflag): array {}

/**
 * @param float $tjd_ut
 * @param int $iflag
 * @param float $geolng
 * @param float $geolat
 * @param float $geoalt
 * @return array
 */
function swe_sol_eclipse_how(float $tjd_ut, int $iflag, float $geolng, float $geolat, float $geoalt): array {}

/**
 * @param float $tjd_start
 * @param int $iflag
 * @param float $geolng
 * @param float $geolat
 * @param float $geoalt
 * @param int $backw
 * @return array
 */
function swe_sol_eclipse_when_loc(
    float $tjd_start,
    int $iflag,
    float $geolng,
    float $geolat,
    float $geoalt,
    int $backw
): array {}

/**
 * @param float $tjd_ut
 * @param int $ipl
 * @param string $star
 * @param int $iflag
 * @param float $geolng
 * @param float $geolat
 * @param float $geoalt
 * @param int $backw
 * @return array
 */
function swe_lun_occult_when_loc(
    float $tjd_ut,
    int $ipl,
    string $star,
    int $iflag,
    float $geolng,
    float $geolat,
    float $geoalt,
    int $backw
): array {}

/**
 * @param float $tjd_start
 * @param int $iflag
 * @param int $ifltype
 * @param int $backw
 * @return array
 */
function swe_sol_eclipse_when_glob(float $tjd_start, int $iflag, int $ifltype, int $backw): array {}

/**
 * @param float $tjd_ut
 * @param int $ipl
 * @param string $star
 * @param int $iflag
 * @param int $ifltype
 * @param int $backw
 * @return array
 */
function swe_lun_occult_when_glob(
    float $tjd_ut,
    int $ipl,
    string $star,
    int $iflag,
    int $ifltype,
    int $backw)
: array {}

/**
 * @param float $tjd_ut
 * @param int $iflag
 * @param float $geolng
 * @param float $geolat
 * @param float $geoalt
 * @return array
 */
function swe_lun_eclipse_how(float $tjd_ut, int $iflag, float $geolng, float $geolat, float $geoalt): array {}

/**
 * @param float $tjd_ut
 * @param int $iflag
 * @param int $ifltype
 * @param int $backw
 * @return array
 */
function swe_lun_eclipse_when(float $tjd_ut, int $iflag, int $ifltype, int $backw): array {}

/**
 * @param float $tjd_start
 * @param int $iflag
 * @param float $geolng
 * @param float $geolat
 * @param float $geoalt
 * @param int $backw
 * @return array
 */
function swe_lun_eclipse_when_loc(
    float $tjd_start,
    int $iflag,
    float $geolng,
    float $geolat,
    float $geoalt,
    int $backw
): array {}

/**
 * @param float $tjd_et
 * @param int $ipl
 * @param int $iflag
 * @return array
 */
function swe_pheno(float $tjd_et, int $ipl, int $iflag): array {}

/**
 * @param float $tjd_ut
 * @param int $ipl
 * @param int $iflag
 * @return array
 */
function swe_pheno_ut(float $tjd_ut, int $ipl, int $iflag): array {}

/**
 * @param float $inalt
 * @param float $atpress
 * @param float $attemp
 * @param int $calc_flag
 * @return float
 */
function swe_refrac(float $inalt, float $atpress, float $attemp, int $calc_flag): float {}

/**
 * @param float $inalt
 * @param float $geoalt
 * @param float $atpress
 * @param float $attemp
 * @param float $lapse_rate
 * @param int $calc_flag
 * @return array
 */
function swe_refrac_extended(
    float $inalt,
    float $geoalt,
    float $atpress,
    float $attemp,
    float $lapse_rate,
    int $calc_flag
): array {}

/**
 * @param float $lapse_rate Temperature lapse rate in K/m.
 * @return void
 */
function swe_set_lapse_rate(float $lapse_rate): void {}

/**
 * @param float $tjdstart
 * @param float $geolon
 * @param float $geolat
 * @param float $geoalt
 * @param float $atpress
 * @param float $attemp
 * @param float $athum
 * @param float $atuom
 * @param float $oage
 * @param float $oeyes
 * @param float $omono
 * @param float $ozoom
 * @param float $odia
 * @param float $otrans
 * @param string $objectname
 * @param int $event_type
 * @param int $helflag
 * @return array
 */
function swe_heliacal_ut(
    float $tjdstart,
    float $geolon,
    float $geolat,
    float $geoalt,
    float $atpress,
    float $attemp,
    float $athum,
    float $atuom,
    float $oage,
    float $oeyes,
    float $omono,
    float $ozoom,
    float $odia,
    float $otrans,
    string $objectname,
    int $event_type,
    int $helflag
): array {}

/**
 * @param float $tjdstart
 * @param float $geolon
 * @param float $geolat
 * @param float $geoalt
 * @param float $atpress
 * @param float $attemp
 * @param float $athum
 * @param float $atuom
 * @param float $oage
 * @param float $oeyes
 * @param float $omono
 * @param float $ozoom
 * @param float $odia
 * @param float $otrans
 * @param string $objectname
 * @param int $event_type
 * @param int $helflag
 * @return array
 */
function swe_heliacal_pheno_ut(
    float $tjdstart,
    float $geolon,
    float $geolat,
    float $geoalt,
    float $atpress,
    float $attemp,
    float $athum,
    float $atuom,
    float $oage,
    float $oeyes,
    float $omono,
    float $ozoom,
    float $odia,
    float $otrans,
    string $objectname,
    int $event_type,
    int $helflag
): array {}

/**
 * @param float $tjdstart
 * @param float $geolon
 * @param float $geolat
 * @param float $geoalt
 * @param float $atpress
 * @param float $attemp
 * @param float $athum
 * @param float $atuom
 * @param float $oage
 * @param float $oeyes
 * @param float $omono
 * @param float $ozoom
 * @param float $odia
 * @param float $otrans
 * @param string $objectname
 * @param int $helflag
 * @return array
 */
function swe_vis_limit_mag(
    float $tjdstart,
    float $geolon,
    float $geolat,
    float $geoalt,
    float $atpress,
    float $attemp,
    float $athum,
    float $atuom,
    float $oage,
    float $oeyes,
    float $omono,
    float $ozoom,
    float $odia,
    float $otrans,
    string $objectname,
    int $helflag
): array {}

/**
 * @param float $tjd_ut
 * @param int $calc_flag
 * @param float $geolon
 * @param float $geolat
 * @param float $geoalt
 * @param float $atpress
 * @param float $attemp
 * @param float $xin0
 * @param float $xin1
 * @return array
 */
function swe_azalt(
    float $tjd_ut,
    int $calc_flag,
    float $geolon,
    float $geolat,
    float $geoalt,
    float $atpress,
    float $attemp,
    float $xin0,
    float $xin1
): array {}

/**
 * @param float $tjd_ut
 * @param int $calc_flag
 * @param float $lng
 * @param float $lat
 * @param float $alt
 * @param float $xin0
 * @param float $xin1
 * @return array
 */
function swe_azalt_rev(
    float $tjd_ut,
    int $calc_flag,
    float $lng,
    float $lat,
    float $alt,
    float $xin0,
    float $xin1
): array {}

/**
 * @param float $tjd_ut
 * @param int $ipl
 * @param string|null $starname
 * @param int $epheflag
 * @param int $rsmi
 * @param float $geolon
 * @param float $geolat
 * @param float $geoalt
 * @param float $atpress
 * @param float $attemp
 * @return array
 */
function swe_rise_trans(
    float $tjd_ut,
    int $ipl,
    ?string $starname = null,
    int $epheflag,
    int $rsmi,
    float $geolon,
    float $geolat,
    float $geoalt,
    float $atpress,
    float $attemp
): array {}

/**
 * @param float $tjd_ut
 * @param int $ipl
 * @param string|null $starname
 * @param int $epheflag
 * @param int $rsmi
 * @param float $geolon
 * @param float $geolat
 * @param float $geoalt
 * @param float $atpress
 * @param float $attemp
 * @param float $horhgt
 * @return array
 */
function swe_rise_trans_true_hor(
    float $tjd_ut,
    int $ipl,
    ?string $starname = null,
    int $epheflag,
    int $rsmi,
    float $geolon,
    float $geolat,
    float $geoalt,
    float $atpress,
    float $attemp,
    float $horhgt
): array {}

/**
 * @param float $tjd_et
 * @param int $ipl
 * @param int $iflag
 * @param int $method
 * @return array
 */
function swe_nod_aps(float $tjd_et, int $ipl, int $iflag, int $method): array {}

/**
 * @param float $tjd_ut
 * @param int $ipl
 * @param int $iflag
 * @param int $method
 * @return array
 */
function swe_nod_aps_ut(float $tjd_ut, int $ipl, int $iflag, int $method): array {}

/**
 * @param float $tjd_et
 * @param int $ipl
 * @param int $iflag
 * @return array
 */
function swe_get_orbital_elements(float $tjd_et, int $ipl, int $iflag): array {}

/**
 * @param float $tjd_et
 * @param int $ipl
 * @param int $iflag
 * @return array
 */
function swe_orbit_max_min_true_distance(float $tjd_et, int $ipl, int $iflag): array {}

/**
 * @param float $tjd
 * @return float
 */
function swe_deltat(float $tjd): float {}

/**
 * @param float $tjd
 * @param int $ephe_flat
 * @return array
 */
function swe_deltat_ex(float $tjd, int $ephe_flat): array {}

/**
 * @param float $tjd_et
 * @return array
 */
function swe_time_equ(float $tjd_et): array {}

/**
 * @param float $tjd_lmt
 * @param float $geolon
 * @return array
 */
function swe_lmt_to_lat(float $tjd_lmt, float $geolon): array {}

/**
 * @param float $tjd_lat
 * @param float $geolon
 * @return array
 */
function swe_lat_to_lmt(float $tjd_lat, float $geolon): array {}

/**
 * @param float $tjd_ut
 * @param float $eps
 * @param float $nut
 * @return float
 */
function swe_sidtime0(float $tjd_ut, float $eps, float $nut): float {}

/**
 * @param bool $do_interpolate
 * @return void
 */
function swe_set_interpolate_nut(bool $do_interpolate): void {}

/**
 * @param float $tjd_ut
 * @return float
 */
function swe_sidtime(float $tjd_ut): float {}

/**
 * @param float $lng
 * @param float $lat
 * @param float $dist
 * @param float $eps
 * @return array
 */
function swe_cotrans(float $lng, float $lat, float $dist, float $eps): array {}

/**
 * @param float $lng
 * @param float $lat
 * @param float $dist
 * @param float $lngs
 * @param float $lats
 * @param float $dists
 * @param float $eps
 * @return array
 */
function swe_cotrans_sp(
    float $lng,
    float $lat,
    float $dist,
    float $lngs,
    float $lats,
    float $dists,
    float $eps
): array {}

/**
 * @return float
 */
function swe_get_tid_acc(): float {}

/**
 * @param float $t_acc
 * @return void
 */
function swe_set_tid_acc(float $t_acc): void {}

/**
 * @param float $t_acc
 * @return void
 */
function swe_set_delta_t_userdef(float $t_acc): void {}

/**
 * @param float $deg
 * @return float
 */
function swe_degnorm(float $deg): float {}

/**
 * @param float $rad
 * @return float
 */
function swe_radnorm(float $rad): float {}

/**
 * @param float $x1
 * @param float $x2
 * @return float
 */
function swe_rad_midp(float $x1, float $x2): float {}

/**
 * @param float $x1
 * @param float $x2
 * @return float
 */
function swe_deg_midp(float $x1, float $x2): float {}

/**
 * @param float $ddeg
 * @param int $roundflag
 * @return array
 */
function swe_split_deg(float $ddeg, int $roundflag): array {}

/**
 * @param int $p
 * @return int
 */
function swe_csnorm(int $p): int {}

/**
 * @param int $p1
 * @param int $p2
 * @return int
 */
function swe_difcsn(int $p1, int $p2): int {}

/**
 * @param float $p1
 * @param float $p2
 * @return float
 */
function swe_difdegn(float $p1, float $p2): float {}

/**
 * @param int $p1
 * @param int $p2
 * @return int
 */
function swe_difcs2n(int $p1, int $p2): int {}

/**
 * @param float $p1
 * @param float $p2
 * @return float
 */
function swe_difdeg2n(float $p1, float $p2): float {}

/**
 * @param float $p1
 * @param float $p2
 * @return float
 */
function swe_difrad2n(float $p1, float $p2): float {}

/**
 * @param int $x
 * @return int
 */
function swe_csroundsec(int $x): int {}

/**
 * @param float $x
 * @return int
 */
function swe_d2l(float $x): int {}

/**
 * @param float $jd
 * @return int
 */
function swe_day_of_week(float $jd): int {}

/**
 * @param int $t
 * @param int $sep
 * @param int $suppressZero
 * @return string
 */
function swe_cs2timestr(int $t, int $sep, int $suppressZero): string {}

/**
 * @param int $t
 * @param string $pchar
 * @param string $mchar
 * @return string|null
 */
function swe_cs2lonlatstr(int $t, string $pchar, string $mchar): ?string {}

/**
 * @param int $t
 * @return string
 */
function swe_cs2degstr(int $t): string {}
