--TEST--
Verify star event wrappers preserve input strings and handle errors.
--SKIPIF--
<?php
if (!extension_loaded('swephp')) {
    echo 'skip';
}
?>
--FILE--
<?php

swe_set_ephe_path(__DIR__ . '/../sweph/ephe');

$name = str_repeat('X', 1024);
$originalHash = hash('sha256', $name);

$result = swe_gauquelin_sector(
    2451545.0, SE_SUN, $name,
    SEFLG_SWIEPH, 0,
    8.55, 47.35, 400.0,
    0.0, 10.0
);

echo "Gauquelin sector error handling:\n";
var_dump($result['rc'] < 0);
var_dump(hash('sha256', $name) === $originalHash);

$result = swe_rise_trans_true_hor(
    2451545.0, SE_SUN, $name,
    SEFLG_SWIEPH, SE_CALC_RISE,
    8.55, 47.35, 400.0,
    0.0, 10.0, 0.0
);

echo "Rise transit input safety:\n";
var_dump($result['rc'] < 0);
var_dump(hash('sha256', $name) === $originalHash);

$result = swe_rise_trans_true_hor(
    2451545.0, SE_SUN, 'Polaris',
    SEFLG_SWIEPH, SE_CALC_RISE,
    8.55, 47.35, 400.0,
    0.0, 10.0, 0.0
);

echo "Circumpolar star:\n";
var_dump($result['rc'] === -2);
var_dump(isset($result['serr']) && $result['serr'] !== '');
var_dump(!isset($result['tret']));

?>
--EXPECT--
Gauquelin sector error handling:
bool(true)
bool(true)
Rise transit input safety:
bool(true)
bool(true)
Circumpolar star:
bool(true)
bool(true)
bool(true)
