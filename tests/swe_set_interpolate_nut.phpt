--TEST--
Verify nutation interpolation accuracy and state reset.
--SKIPIF--
<?php
if (!extension_loaded('swephp')) {
    echo 'skip';
}
?>
--FILE--
<?php

swe_set_ephe_path(__DIR__ . '/../sweph/ephe');

$jd = 2451545.0;
$count = 5000;
$step = 0.137;
$interpolated = [];
$errors = [0.0, 0.0, 0.0, 0.0];

function calculate(float $jd): array
{
    $nut = swe_calc($jd, SE_ECL_NUT, 0);
    $moon = swe_calc($jd, SE_MOON, SEFLG_SWIEPH | SEFLG_SPEED);

    if ($nut['rc'] < 0 || $moon['rc'] < 0) {
        throw new RuntimeException('Calculation failed');
    }

    $values = [$nut[2], $nut[3], $moon[0], $moon[3]];

    foreach ($values as $value) {
        if (!is_finite($value)) {
            throw new RuntimeException('Non-finite result');
        }
    }

    return $values;
}

swe_set_interpolate_nut(true);

for ($i = 0; $i < $count; $i++) {
    $interpolated[$i] = calculate($jd + $i * $step);
}

swe_set_interpolate_nut(false);

for ($i = 0; $i < $count; $i++) {
    $exact = calculate($jd + $i * $step);
    $approx = $interpolated[$i];

    for ($j = 0; $j < 4; $j++) {
        $diff = $j === 2
            ? swe_difdeg2n($approx[$j], $exact[$j])
            : $approx[$j] - $exact[$j];

        $errors[$j] = max($errors[$j], abs($diff) * 3600000);
    }
}

echo "Nutation longitude within tolerance:\n";
var_dump($errors[0] <= 3.0);

echo "Nutation obliquity within tolerance:\n";
var_dump($errors[1] <= 3.0);

echo "Moon longitude within tolerance:\n";
var_dump($errors[2] <= 3.0);

echo "Moon speed within tolerance:\n";
var_dump($errors[3] <= 15.0);

swe_set_interpolate_nut(true);
swe_calc($jd - 0.9, SE_ECL_NUT, 0);
$earlier = swe_calc($jd, SE_ECL_NUT, 0);

swe_set_interpolate_nut(false);
swe_set_interpolate_nut(true);
swe_calc($jd + 0.9, SE_ECL_NUT, 0);
$later = swe_calc($jd, SE_ECL_NUT, 0);

echo "Interpolation depends on calculation history:\n";
var_dump(abs($earlier[2] - $later[2]) > 1e-12);

swe_set_interpolate_nut(false);
$before = calculate($jd);

swe_set_interpolate_nut(true);
calculate($jd - 0.5);
calculate($jd);

swe_set_interpolate_nut(false);
$after = calculate($jd);

echo "Exact calculation restored:\n";
var_dump($before === $after);

printf("Compared dates: %d\n", $count);

?>
--EXPECT--
Nutation longitude within tolerance:
bool(true)
Nutation obliquity within tolerance:
bool(true)
Moon longitude within tolerance:
bool(true)
Moon speed within tolerance:
bool(true)
Interpolation depends on calculation history:
bool(true)
Exact calculation restored:
bool(true)
Compared dates: 5000
