--TEST--
Verify wrapper safety and astronomical error handling.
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

$args = [
    2452275.5,
    121.34, 43.57, 100,
    0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
];

$functions = [
    'swe_heliacal_ut',
    'swe_heliacal_pheno_ut',
    'swe_vis_limit_mag',
];

foreach ($functions as $function) {
    $params = array_merge($args, [$name]);

    if ($function !== 'swe_vis_limit_mag') {
        $params[] = SE_HELIACAL_RISING;
    }

    $params[] = SEFLG_SWIEPH;

    $result = $function(...$params);

    echo "$function rejects oversized object name:\n";
    var_dump(
        $result['rc'] === -1 &&
        $result['serr'] === 'Object name is too long'
    );
}

echo "Original PHP string unchanged:\n";
var_dump(hash('sha256', $name) === $originalHash);

$result = swe_rise_trans(
    2451545.0,
    SE_SUN,
    'Polaris',
    SEFLG_SWIEPH,
    SE_CALC_RISE,
    8.55,
    47.35,
    400.0,
    0.0,
    10.0
);

echo "Circumpolar star return code:\n";
var_dump($result['rc'] === -2);

echo "Error message available:\n";
var_dump(isset($result['serr']) && $result['serr'] !== '');

echo "No invalid event time returned:\n";
var_dump(!isset($result['tret']));

?>
--EXPECT--
swe_heliacal_ut rejects oversized object name:
bool(true)
swe_heliacal_pheno_ut rejects oversized object name:
bool(true)
swe_vis_limit_mag rejects oversized object name:
bool(true)
Original PHP string unchanged:
bool(true)
Circumpolar star return code:
bool(true)
Error message available:
bool(true)
No invalid event time returned:
bool(true)
