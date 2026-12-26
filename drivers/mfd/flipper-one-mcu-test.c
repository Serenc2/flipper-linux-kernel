// SPDX-License-Identifier: GPL-2.0-only
/* Included by flipper-one-mcu.c to exercise its private regmap tables. */

#include <kunit/test.h>

static void fomcu_settings_cached(struct kunit *test)
{
	const struct regmap_access_table *table = fomcu_regmap_config.volatile_table;

	KUNIT_ASSERT_NOT_NULL(test, table);
	KUNIT_EXPECT_FALSE(test, regmap_check_range_table(NULL, FOMCU_REG_INTMSK_INPUT, table));
	KUNIT_EXPECT_FALSE(test, regmap_check_range_table(NULL, FOMCU_REG_LEDS_BR_LINK, table));
	KUNIT_EXPECT_FALSE(test, regmap_check_range_table(NULL, FOMCU_REG_LEDS_COLOR_LINK4, table));
}

static void fomcu_commands_volatile(struct kunit *test)
{
	const struct regmap_access_table *table = fomcu_regmap_config.volatile_table;

	KUNIT_ASSERT_NOT_NULL(test, table);
	KUNIT_EXPECT_FALSE(test, regmap_check_range_table(NULL, FOMCU_REG_HAPTIC, table));
	KUNIT_EXPECT_TRUE(test, regmap_check_range_table(NULL, FOMCU_REG_SYSRST_MODE, table));
}

static void fomcu_input_boundary(struct kunit *test)
{
	const struct regmap_config *cfg = &fomcu_regmap_config;
	unsigned int last_mask = FOMCU_REG_INPUT_BTNS - cfg->reg_stride;

	KUNIT_ASSERT_NOT_NULL(test, cfg->wr_table);
	KUNIT_ASSERT_NOT_NULL(test, cfg->volatile_table);
	KUNIT_EXPECT_TRUE(test, regmap_check_range_table(NULL, last_mask, cfg->wr_table));
	KUNIT_EXPECT_FALSE(test, regmap_check_range_table(NULL, FOMCU_REG_INPUT_BTNS,
							 cfg->wr_table));
	KUNIT_EXPECT_TRUE(test, regmap_check_range_table(NULL, FOMCU_REG_INPUT_BTNS,
							cfg->volatile_table));
}

static void fomcu_irq_status_precious(struct kunit *test)
{
	const struct regmap_access_table *table = fomcu_regmap_config.precious_table;

	KUNIT_ASSERT_NOT_NULL(test, table);
	KUNIT_EXPECT_TRUE(test, regmap_check_range_table(NULL, FOMCU_REG_INTSTS_INPUT, table));
	KUNIT_EXPECT_FALSE(test, regmap_check_range_table(NULL, FOMCU_REG_INTMSK_INPUT, table));
}

static struct kunit_case fomcu_cases[] = {
	KUNIT_CASE(fomcu_settings_cached),
	KUNIT_CASE(fomcu_commands_volatile),
	KUNIT_CASE(fomcu_input_boundary),
	KUNIT_CASE(fomcu_irq_status_precious),
	{}
};

static struct kunit_suite fomcu_suite = {
	.name = "flipper-one-mcu",
	.test_cases = fomcu_cases,
};

kunit_test_suite(fomcu_suite);
