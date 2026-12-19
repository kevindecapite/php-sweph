--TEST--
Verify atmospheric lapse rate configuration.
--SKIPIF--
<?php
if (!extension_loaded('swephp')) {
    echo 'skip';
}
?>
--FILE--
<?php

$tjd = 2451545.0;
$lon = 8.55;
$lat = 47.35;
$alt = 2000.0;
$pressure = 800.0;
$temperature = 10.0;

$changed = false;
$geometryUnchanged = true;
$restored = true;
$finite = true;

for ($height = -3.0; $height <= 0.0; $height += 0.02) {
    $equ = swe_azalt_rev(
        $tjd, SE_HOR2EQU,
        $lon, $lat, $alt,
        90.0, $height
    );

    swe_set_lapse_rate(0.0065);

    $original = swe_azalt(
        $tjd, SE_EQU2HOR,
        $lon, $lat, $alt,
        $pressure, $temperature,
        $equ[0], $equ[1]
    );

    swe_set_lapse_rate(0.001);

    $modified = swe_azalt(
        $tjd, SE_EQU2HOR,
        $lon, $lat, $alt,
        $pressure, $temperature,
        $equ[0], $equ[1]
    );

    swe_set_lapse_rate(0.0065);

    $reset = swe_azalt(
        $tjd, SE_EQU2HOR,
        $lon, $lat, $alt,
        $pressure, $temperature,
        $equ[0], $equ[1]
    );

    $changed = $changed ||
        abs($original[2] - $modified[2]) > 1e-8;

    for ($i = 0; $i < 3; $i++) {
        $finite = $finite &&
            is_finite($original[$i]) &&
            is_finite($modified[$i]) &&
            is_finite($reset[$i]);

        $restored = $restored &&
            abs($original[$i] - $reset[$i]) < 1e-9;
    }

    $geometryUnchanged = $geometryUnchanged &&
        abs($original[0] - $modified[0]) < 1e-9 &&
        abs($original[1] - $modified[1]) < 1e-9;
}

echo "Finite results:\n";
var_dump($finite);

echo "Apparent altitude changed:\n";
var_dump($changed);

echo "Geometric coordinates unchanged:\n";
var_dump($geometryUnchanged);

echo "Default result restored:\n";
var_dump($restored);

?>
--EXPECT--
Finite results:
bool(true)
Apparent altitude changed:
bool(true)
Geometric coordinates unchanged:
bool(true)
Default result restored:
bool(true)
