--TEST--
Verify additional Swiss Ephemeris constants.
--SKIPIF--
<?php
if (!extension_loaded('swephp')) {
    echo 'skip';
}
?>
--FILE--
<?php

$expected = [
    'SEFLG_ASTROMETRIC' => SEFLG_NOABERR | SEFLG_NOGDEFL,
    'SEFLG_ORBEL_AA' => SEFLG_TOPOCTR,
    'SEFLG_TROPICAL' => 0,

    'SE_SIDBIT_USER_UT' => 1024,

    'SE_ECL_ALLTYPES_LUNAR' => SE_ECL_TOTAL | SE_ECL_PARTIAL | SE_ECL_PENUMBRAL,
    'SE_ECL_ALLTYPES_SOLAR' => SE_ECL_CENTRAL | SE_ECL_NONCENTRAL | SE_ECL_TOTAL | SE_ECL_ANNULAR | SE_ECL_PARTIAL | SE_ECL_ANNULAR_TOTAL,
    'SE_ECL_HYBRID' => SE_ECL_ANNULAR_TOTAL,
    'SE_ECL_OCC_BEG_DAYLIGHT' => 8192,
    'SE_ECL_OCC_END_DAYLIGHT' => 16384,
    'SE_ECL_PARTBEG_VISIBLE' => 512,
    'SE_ECL_PARTEND_VISIBLE' => 4096,
    'SE_ECL_PENUMBBEG_VISIBLE' => 8192,
    'SE_ECL_PENUMBEND_VISIBLE' => 16384,
    'SE_ECL_TOTBEG_VISIBLE' => 1024,
    'SE_ECL_TOTEND_VISIBLE' => 2048,

    'SE_MORNING_FIRST' => SE_HELIACAL_RISING,
    'SE_EVENING_LAST' => SE_HELIACAL_SETTING,
    'SE_PHOTOPIC_FLAG' => 0,
    'SE_SCOTOPIC_FLAG' => 1,
    'SE_MIXEDOPIC_FLAG' => 2,

    'SE_AUNIT_TO_KM' => 149597870.700,
    'SE_AUNIT_TO_LIGHTYEAR' => 1.0 / 63241.07708427,
    'SE_AUNIT_TO_PARSEC' => 1.0 / 206264.8062471,

    'SE_DELTAT_AUTOMATIC' => -1.0E-10,

    'SE_DE_NUMBER' => 441,
    'SE_PLMOON_OFFSET' => 9000,

    'SE_FNAME_DE200' => 'de200.eph',
    'SE_FNAME_DE403' => 'de403.eph',
    'SE_FNAME_DE404' => 'de404.eph',
    'SE_FNAME_DE405' => 'de405.eph',
    'SE_FNAME_DE406' => 'de406.eph',
    'SE_FNAME_DE431' => 'de431.eph',
    'SE_FNAME_DE441' => 'de441.eph',
    'SE_FNAME_DFT' => 'de441.eph',
];

$constants = get_defined_constants(true)['swephp'];
$passed = 0;

foreach ($expected as $name => $value) {
    if (!array_key_exists($name, $constants)) {
        echo "Missing constant: $name\n";
        continue;
    }

    if ($constants[$name] !== $value) {
        echo "Incorrect constant: $name\n";
        var_dump($value, $constants[$name]);
        continue;
    }

    $passed++;
}

printf("Verified constants: %d/%d\n", $passed, count($expected));

?>
--EXPECT--
Verified constants: 34/34
