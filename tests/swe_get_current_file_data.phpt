--TEST--
Test ephemeris file data and invalid file indices.
--SKIPIF--
<?php
if (!extension_loaded('swephp')) {
    echo 'skip';
}
?>
--FILE--
<?php
swe_set_ephe_path(__DIR__ . '/../sweph/ephe');

$jd = 2452275.5;

$result = swe_calc($jd, SE_SUN, SEFLG_SWIEPH);

var_dump($result['rc'] >= 0);

$data = swe_get_current_file_data(0);

var_dump(is_array($data));

if (is_array($data)) {
    var_dump(basename($data['path']));
    var_dump($data['denum']);
    var_dump($data['tfstart'] <= $jd && $data['tfend'] >= $jd);
}

var_dump(swe_get_current_file_data(1));
var_dump(swe_get_current_file_data(2));
var_dump(swe_get_current_file_data(-1));
var_dump(swe_get_current_file_data(5));
?>
--EXPECT--
bool(true)
bool(true)
string(11) "sepl_18.se3"
int(441)
bool(true)
NULL
NULL
NULL
NULL