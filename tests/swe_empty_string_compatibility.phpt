--TEST--
Preserve NULL return behavior for empty string arguments.
--SKIPIF--
<?php
if (!extension_loaded('swephp')) {
    echo 'skip';
}
?>
--FILE--
<?php

$cases = [
    'swe_houses' => [2451545.0, 47.35, 8.55, ''],
    'swe_houses_ex' => [2451545.0, 0, 47.35, 8.55, ''],
    'swe_houses_ex2' => [2451545.0, 0, 47.35, 8.55, ''],
    'swe_houses_armc' => [120.0, 47.35, 23.4, ''],
    'swe_houses_armc_ex2' => [120.0, 47.35, 23.4, ''],
    'swe_house_pos' => [120.0, 47.35, 23.4, '', 30.0, 0.0],
    'swe_house_name' => [''],
    'swe_cs2lonlatstr' => [360000, '', 'W'],
];

foreach ($cases as $function => $args) {
    echo "$function:\n";
    var_dump($function(...$args));
}

?>
--EXPECT--
swe_houses:
NULL
swe_houses_ex:
NULL
swe_houses_ex2:
NULL
swe_houses_armc:
NULL
swe_houses_armc_ex2:
NULL
swe_house_pos:
NULL
swe_house_name:
NULL
swe_cs2lonlatstr:
NULL
