--TEST--
Basic test
--SKIPIF--
<?php
if (!extension_loaded('swephp')) {
    echo 'skip';
}
?>
--FILE--
<?php

include 'utility/Format.php';
swe_set_ephe_path('./sweph/ephe');

$geo = array(12.1, 49.0, 330);
$tjd_ut = 2454503.06;
$atpress = 0;
$atemp = 30;

for ($p = SE_SUN; $p <= SE_PLUTO; $p++) {
    $pnam = swe_get_planet_name($p);
    $rv = Format::round(swe_calc_ut($tjd_ut, $p, SEFLG_SWIEPH));

    $xin0 = $rv[0];
    $xin1 = $rv[1];

    echo "swe_azalt($tjd_ut, SE_ECL2HOR, $geo[0], $geo[1], $geo[2], $atpress, $atemp, $xin0, $xin1)\n";
    $rv = Format::round(swe_azalt($tjd_ut, SE_ECL2HOR, $geo[0], $geo[1], $geo[2], $atpress, $atemp, $xin0, $xin1));
    printf("planet %s\tlon=%f\tlat=%f\nhorizon coordinates\n", $pnam, $xin0, $xin1);
    var_dump($rv);

    $azi = $rv[0];
    $talt = $rv[1];

    echo "swe_azalt_rev($tjd_ut, SE_HOR2ECL, $geo[0], $geo[1], $geo[2], $azi, $talt)\n";
    $rv = Format::round(swe_azalt_rev($tjd_ut, SE_HOR2ECL, $geo[0], $geo[1], $geo[2], $azi, $talt));
    printf("converted back\tlon=%f\tlat=%f\n", $rv[0], $rv[1]);

    echo "swe_refrac($talt, $atpress, $atemp, SE_TRUE_TO_APP)\n";
    $appalt = swe_refrac($talt, $atpress, $atemp, SE_TRUE_TO_APP);
    printf("app. alt = %f\n", round($appalt, 6));

    echo "swe_refrac_extended($talt, $geo[2], $atpress, $atemp, 10.0, SE_TRUE_TO_APP)\n";
    $rv = Format::round(swe_refrac_extended($talt, $geo[2], $atpress, $atemp, 10.0, SE_TRUE_TO_APP));
    var_dump($rv);
}

?>
--EXPECT--
swe_azalt(2454503.06, SE_ECL2HOR, 12.1, 49, 330, 0, 30, 317.13145, -8.1E-5)
planet Sun	lon=317.131450	lat=-0.000081
horizon coordinates
array(3) {
  [0]=>
  float(31.000508)
  [1]=>
  float(19.979725)
  [2]=>
  float(20.019722)
}
swe_azalt_rev(2454503.06, SE_HOR2ECL, 12.1, 49, 330, 31.000508, 19.979725)
converted back	lon=317.131450	lat=-0.000081
swe_refrac(19.979725, 0, 30, SE_TRUE_TO_APP)
app. alt = 19.979725
swe_refrac_extended(19.979725, 330, 0, 30, 10.0, SE_TRUE_TO_APP)
array(6) {
  ["rc"]=>
  int(19)
  [0]=>
  float(19.979725)
  [1]=>
  float(19.976138)
  [2]=>
  float(-0.003586)
  [3]=>
  float(-0.582825)
  ["retflag"]=>
  float(19.976138)
}
swe_azalt(2454503.06, SE_ECL2HOR, 12.1, 49, 330, 0, 30, 309.888398, -1.616415)
planet Moon	lon=309.888398	lat=-1.616415
horizon coordinates
array(3) {
  [0]=>
  float(35.830422)
  [1]=>
  float(14.168708)
  [2]=>
  float(14.225327)
}
swe_azalt_rev(2454503.06, SE_HOR2ECL, 12.1, 49, 330, 35.830422, 14.168708)
converted back	lon=309.888398	lat=-1.616415
swe_refrac(14.168708, 0, 30, SE_TRUE_TO_APP)
app. alt = 14.168708
swe_refrac_extended(14.168708, 330, 0, 30, 10.0, SE_TRUE_TO_APP)
array(6) {
  ["rc"]=>
  int(14)
  [0]=>
  float(14.168708)
  [1]=>
  float(14.16362)
  [2]=>
  float(-0.005087)
  [3]=>
  float(-0.582825)
  ["retflag"]=>
  float(14.16362)
}
swe_azalt(2454503.06, SE_ECL2HOR, 12.1, 49, 330, 0, 30, 317.58169, 3.572776)
planet Mercury	lon=317.581690	lat=3.572776
horizon coordinates
array(3) {
  [0]=>
  float(33.015527)
  [1]=>
  float(23.054618)
  [2]=>
  float(23.088823)
}
swe_azalt_rev(2454503.06, SE_HOR2ECL, 12.1, 49, 330, 33.015527, 23.054618)
converted back	lon=317.581690	lat=3.572775
swe_refrac(23.054618, 0, 30, SE_TRUE_TO_APP)
app. alt = 23.054618
swe_refrac_extended(23.054618, 330, 0, 30, 10.0, SE_TRUE_TO_APP)
array(6) {
  ["rc"]=>
  int(23)
  [0]=>
  float(23.054618)
  [1]=>
  float(23.051552)
  [2]=>
  float(-0.003065)
  [3]=>
  float(-0.582825)
  ["retflag"]=>
  float(23.051552)
}
swe_azalt(2454503.06, SE_ECL2HOR, 12.1, 49, 330, 0, 30, 286.274617, 0.458249)
planet Venus	lon=286.274617	lat=0.458249
horizon coordinates
array(3) {
  [0]=>
  float(55.087222)
  [1]=>
  float(0.074098)
  [2]=>
  float(0.490624)
}
swe_azalt_rev(2454503.06, SE_HOR2ECL, 12.1, 49, 330, 55.087222, 0.074098)
converted back	lon=286.274617	lat=0.458248
swe_refrac(0.074098, 0, 30, SE_TRUE_TO_APP)
app. alt = 0.074098
swe_refrac_extended(0.074098, 330, 0, 30, 10.0, SE_TRUE_TO_APP)
array(6) {
  ["rc"]=>
  int(0)
  [0]=>
  float(0.074098)
  [1]=>
  float(0.030373)
  [2]=>
  float(-0.043724)
  [3]=>
  float(-0.582825)
  ["retflag"]=>
  float(0.030373)
}
swe_azalt(2454503.06, SE_ECL2HOR, 12.1, 49, 330, 0, 30, 84.347673, 3.269827)
planet Mars	lon=84.347673	lat=3.269827
horizon coordinates
array(3) {
  [0]=>
  float(249.152268)
  [1]=>
  float(17.317286)
  [2]=>
  float(17.363767)
}
swe_azalt_rev(2454503.06, SE_HOR2ECL, 12.1, 49, 330, 249.152268, 17.317286)
converted back	lon=84.347673	lat=3.269826
swe_refrac(17.317286, 0, 30, SE_TRUE_TO_APP)
app. alt = 17.317286
swe_refrac_extended(17.317286, 330, 0, 30, 10.0, SE_TRUE_TO_APP)
array(6) {
  ["rc"]=>
  int(17)
  [0]=>
  float(17.317286)
  [1]=>
  float(17.313115)
  [2]=>
  float(-0.00417)
  [3]=>
  float(-0.582825)
  ["retflag"]=>
  float(17.313115)
}
swe_azalt(2454503.06, SE_ECL2HOR, 12.1, 49, 330, 0, 30, 281.081047, 0.116113)
planet Jupiter	lon=281.081047	lat=0.116113
horizon coordinates
array(3) {
  [0]=>
  float(58.699496)
  [1]=>
  float(-3.675368)
  [2]=>
  float(-3.675368)
}
swe_azalt_rev(2454503.06, SE_HOR2ECL, 12.1, 49, 330, 58.699496, -3.675368)
converted back	lon=281.081047	lat=0.116113
swe_refrac(-3.675368, 0, 30, SE_TRUE_TO_APP)
app. alt = -3.675368
swe_refrac_extended(-3.675368, 330, 0, 30, 10.0, SE_TRUE_TO_APP)
array(6) {
  ["rc"]=>
  int(-3)
  [0]=>
  float(-3.675368)
  [1]=>
  float(-3.675368)
  [2]=>
  float(0)
  [3]=>
  float(-0.582825)
  ["retflag"]=>
  float(-3.675368)
}
swe_azalt(2454503.06, SE_ECL2HOR, 12.1, 49, 330, 0, 30, 156.556641, 1.807919)
planet Saturn	lon=156.556641	lat=1.807919
horizon coordinates
array(3) {
  [0]=>
  float(192.185196)
  [1]=>
  float(-29.463314)
  [2]=>
  float(-29.463314)
}
swe_azalt_rev(2454503.06, SE_HOR2ECL, 12.1, 49, 330, 192.185196, -29.463314)
converted back	lon=156.556641	lat=1.807919
swe_refrac(-29.463314, 0, 30, SE_TRUE_TO_APP)
app. alt = -29.463314
swe_refrac_extended(-29.463314, 330, 0, 30, 10.0, SE_TRUE_TO_APP)
array(6) {
  ["rc"]=>
  int(-29)
  [0]=>
  float(-29.463314)
  [1]=>
  float(-29.463314)
  [2]=>
  float(0)
  [3]=>
  float(-0.582825)
  ["retflag"]=>
  float(-29.463314)
}
swe_azalt(2454503.06, SE_ECL2HOR, 12.1, 49, 330, 0, 30, 346.911445, -0.738809)
planet Uranus	lon=346.911445	lat=-0.738809
horizon coordinates
array(3) {
  [0]=>
  float(1.848697)
  [1]=>
  float(35.134975)
  [2]=>
  float(35.155708)
}
swe_azalt_rev(2454503.06, SE_HOR2ECL, 12.1, 49, 330, 1.848697, 35.134975)
converted back	lon=346.911445	lat=-0.738809
swe_refrac(35.134975, 0, 30, SE_TRUE_TO_APP)
app. alt = 35.134975
swe_refrac_extended(35.134975, 330, 0, 30, 10.0, SE_TRUE_TO_APP)
array(6) {
  ["rc"]=>
  int(35)
  [0]=>
  float(35.134975)
  [1]=>
  float(35.133118)
  [2]=>
  float(-0.001856)
  [3]=>
  float(-0.582825)
  ["retflag"]=>
  float(35.133118)
}
swe_azalt(2454503.06, SE_ECL2HOR, 12.1, 49, 330, 0, 30, 321.544646, -0.292382)
planet Neptune	lon=321.544646	lat=-0.292382
horizon coordinates
array(3) {
  [0]=>
  float(27.052448)
  [1]=>
  float(22.432808)
  [2]=>
  float(22.468063)
}
swe_azalt_rev(2454503.06, SE_HOR2ECL, 12.1, 49, 330, 27.052448, 22.432808)
converted back	lon=321.544645	lat=-0.292382
swe_refrac(22.432808, 0, 30, SE_TRUE_TO_APP)
app. alt = 22.432808
swe_refrac_extended(22.432808, 330, 0, 30, 10.0, SE_TRUE_TO_APP)
array(6) {
  ["rc"]=>
  int(22)
  [0]=>
  float(22.432808)
  [1]=>
  float(22.429647)
  [2]=>
  float(-0.00316)
  [3]=>
  float(-0.582825)
  ["retflag"]=>
  float(22.429647)
}
swe_azalt(2454503.06, SE_ECL2HOR, 12.1, 49, 330, 0, 30, 270.338458, 6.283562)
planet Pluto	lon=270.338458	lat=6.283562
horizon coordinates
array(3) {
  [0]=>
  float(70.859343)
  [1]=>
  float(-6.169857)
  [2]=>
  float(-6.169857)
}
swe_azalt_rev(2454503.06, SE_HOR2ECL, 12.1, 49, 330, 70.859343, -6.169857)
converted back	lon=270.338458	lat=6.283561
swe_refrac(-6.169857, 0, 30, SE_TRUE_TO_APP)
app. alt = -6.169857
swe_refrac_extended(-6.169857, 330, 0, 30, 10.0, SE_TRUE_TO_APP)
array(6) {
  ["rc"]=>
  int(-6)
  [0]=>
  float(-6.169857)
  [1]=>
  float(-6.169857)
  [2]=>
  float(0)
  [3]=>
  float(-0.582825)
  ["retflag"]=>
  float(-6.169857)
}
