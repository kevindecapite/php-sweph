--TEST--
Verify repeated ephemeris path configuration does not leak PHP memory.
--SKIPIF--
<?php
if (!extension_loaded('swephp')) {
    echo 'skip';
}
?>
--FILE--
<?php

$path = __DIR__ . '/../sweph/ephe';

for ($i = 0; $i < 10; $i++) {
    swe_set_ephe_path($path);
}

$before = memory_get_usage();

for ($i = 0; $i < 256; $i++) {
    swe_set_ephe_path($path);
}

$after = memory_get_usage();

echo "No significant PHP memory growth:\n";
var_dump(($after - $before) <= 4096);

swe_set_ephe_path(null);

$result = swe_calc_ut(2451545.0, SE_SUN, SEFLG_SWIEPH);

echo "Calculation after path reset:\n";
var_dump($result['rc'] >= 0);

?>
--EXPECT--
No significant PHP memory growth:
bool(true)
Calculation after path reset:
bool(true)
