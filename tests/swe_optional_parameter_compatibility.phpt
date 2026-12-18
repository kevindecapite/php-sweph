--TEST--
Verify optional and nullable PHP parameters.
--SKIPIF--
<?php
if (!extension_loaded('swephp')) {
    echo 'skip';
}
?>
--FILE--
<?php

echo "Ephemeris path omitted:\n";
var_dump(swe_set_ephe_path());

echo "Ephemeris path explicitly null:\n";
var_dump(swe_set_ephe_path(null));

echo "Gregorian date conversion:\n";
var_dump(swe_date_conversion(2000, 1, 1, 12.0, 'g'));

echo "Julian date conversion:\n";
var_dump(swe_date_conversion(2000, 1, 1, 12.0, 'j'));

foreach (['swe_rise_trans', 'swe_rise_trans_true_hor'] as $function) {
    $args = [
        2451545.0,
        SE_SUN,
        '',
        SEFLG_SWIEPH,
        SE_CALC_RISE,
        8.55, 47.35, 400.0,
        0.0, 10.0,
    ];

    if ($function === 'swe_rise_trans_true_hor') {
        $args[] = 0.0;
    }

    $empty = $function(...$args);

    $args[2] = null;
    $nullable = $function(...$args);

    echo "$function:\n";
    var_dump($empty['rc'] >= 0);
    var_dump($empty === $nullable);
}

?>
--EXPECT--
Ephemeris path omitted:
NULL
Ephemeris path explicitly null:
NULL
Gregorian date conversion:
float(2451545)
Julian date conversion:
float(2451558)
swe_rise_trans:
bool(true)
bool(true)
swe_rise_trans_true_hor:
bool(true)
bool(true)
