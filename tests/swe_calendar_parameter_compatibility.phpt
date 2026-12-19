--TEST--
Preserve historical calendar parameter behavior.
--SKIPIF--
<?php
if (!extension_loaded('swephp')) {
    echo 'skip';
}
?>
--FILE--
<?php

echo "Julian day with omitted calendar:\n";
var_dump(swe_julday(2000, 1, 1, 12.0));

echo "Julian day with Gregorian calendar:\n";
var_dump(swe_julday(2000, 1, 1, 12.0, SE_GREG_CAL));

echo "Julian day with Julian calendar:\n";
var_dump(swe_julday(2000, 1, 1, 12.0, SE_JUL_CAL));

echo "Julian day with explicit null:\n";
var_dump(swe_julday(2000, 1, 1, 12.0, null));

echo "Reverse conversion with omitted calendar:\n";
var_dump(
    swe_revjul(2451545.0) ===
    swe_revjul(2451545.0, SE_GREG_CAL)
);

echo "Reverse conversion with explicit null:\n";
var_dump(
    swe_revjul(2451545.0, null) ===
    swe_revjul(2451545.0, SE_JUL_CAL)
);

?>
--EXPECT--
Julian day with omitted calendar:
float(2451545)
Julian day with Gregorian calendar:
float(2451545)
Julian day with Julian calendar:
float(2451558)
Julian day with explicit null:
float(2451558)
Reverse conversion with omitted calendar:
bool(true)
Reverse conversion with explicit null:
bool(true)
