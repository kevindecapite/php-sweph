--TEST--
Verify fixed-star wrappers preserve PHP input strings.
--SKIPIF--
<?php
if (!extension_loaded('swephp')) {
    echo 'skip';
}
?>
--FILE--
<?php

swe_set_ephe_path(__DIR__ . '/../sweph/ephe');

$functions = [
    'swe_fixstar',
    'swe_fixstar_ut',
    'swe_fixstar_mag',
    'swe_fixstar2',
    'swe_fixstar2_ut',
    'swe_fixstar2_mag',
];

foreach ($functions as $function) {
    $name = str_repeat('X', 1024);
    $originalHash = hash('sha256', $name);

    if (substr($function, -4) === '_mag') {
        $result = $function($name);
    } else {
        $result = $function($name, 2451545.0, SEFLG_SWIEPH);
    }

    echo "$function:\n";
    var_dump($result['rc'] < 0);
    var_dump(hash('sha256', $name) === $originalHash);
}

?>
--EXPECT--
swe_fixstar:
bool(true)
bool(true)
swe_fixstar_ut:
bool(true)
bool(true)
swe_fixstar_mag:
bool(true)
bool(true)
swe_fixstar2:
bool(true)
bool(true)
swe_fixstar2_ut:
bool(true)
bool(true)
swe_fixstar2_mag:
bool(true)
bool(true)
