--TEST--
Verify Development Ephemeris number.
--SKIPIF--
<?php
if (!extension_loaded('swephp')) {
    echo 'skip';
}
?>
--FILE--
<?php

swe_close();

echo "Before calculation:\n";
var_dump(swe_get_denum());

swe_set_ephe_path(__DIR__ . '/../sweph/ephe');
$result = swe_calc_ut(2451545.0, SE_SUN, SEFLG_SWIEPH);

echo "Successful calculation:\n";
var_dump($result['rc'] >= 0);

echo "After calculation:\n";
var_dump(swe_get_denum());

echo "Matches default DE number:\n";
var_dump(swe_get_denum() === SE_DE_NUMBER);

echo "Return type metadata valid:\n";
$reflection = new ReflectionFunction('swe_get_denum');

if (PHP_VERSION_ID >= 80000) {
    var_dump((string) $reflection->getReturnType() === 'int');
} else {
    var_dump(!$reflection->hasReturnType());
}

?>
--EXPECT--
Before calculation:
int(441)
Successful calculation:
bool(true)
After calculation:
int(441)
Matches default DE number:
bool(true)
Return type metadata valid:
bool(true)
