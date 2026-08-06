#ifndef __GAIL_TEST_VALUE_H__
#define __GAIL_TEST_VALUE_H__

#include "config.h"

#include <atk/atk.h>

#ifdef HAVE_ATK_VALUE_2_12

static void
gail_test_value_store_number (AtkValue *value,
                              GValue   *result,
                              gdouble   number)
{
  if (G_VALUE_TYPE (result) == 0)
    g_value_init (result,
                  atk_object_get_role (ATK_OBJECT (value)) ==
                  ATK_ROLE_SPLIT_PANE ? G_TYPE_INT : G_TYPE_DOUBLE);

  if (G_VALUE_HOLDS_INT (result))
    g_value_set_int (result, (gint) number);
  else
    {
      g_return_if_fail (G_VALUE_HOLDS_DOUBLE (result));
      g_value_set_double (result, number);
    }
}

static void
gail_test_value_get_current_value (AtkValue *value,
                                   GValue   *result)
{
  gdouble number;

  atk_value_get_value_and_text (value, &number, NULL);
  gail_test_value_store_number (value, result, number);
}

static void
gail_test_value_get_limit (AtkValue *value,
                           GValue   *result,
                           gboolean  upper)
{
  AtkRange *range;
  gdouble number;

  range = atk_value_get_range (value);
  g_return_if_fail (range != NULL);

  if (upper)
    number = atk_range_get_upper_limit (range);
  else
    number = atk_range_get_lower_limit (range);

  atk_range_free (range);
  gail_test_value_store_number (value, result, number);
}

#define gail_test_value_get_minimum_value(value, result) \
  gail_test_value_get_limit ((value), (result), FALSE)

#define gail_test_value_get_maximum_value(value, result) \
  gail_test_value_get_limit ((value), (result), TRUE)

#define GAIL_TEST_VALUE_NUMBER(value)                        \
  (G_VALUE_HOLDS_INT (value)                                \
   ? (gdouble) g_value_get_int (value)                       \
   : g_value_get_double (value))

#define gail_test_value_set_current_value(value, new_value)  \
  (atk_value_set_value ((value),                             \
                        GAIL_TEST_VALUE_NUMBER (new_value)), \
   TRUE)

#else

#define GAIL_TEST_VALUE_IFACE(value) \
  ATK_VALUE_GET_IFACE (value)

#define gail_test_value_get_current_value(value, result)     \
  (GAIL_TEST_VALUE_IFACE (value)->get_current_value (        \
     (value), (result)))

#define gail_test_value_get_minimum_value(value, result)     \
  (GAIL_TEST_VALUE_IFACE (value)->get_minimum_value (        \
     (value), (result)))

#define gail_test_value_get_maximum_value(value, result)     \
  (GAIL_TEST_VALUE_IFACE (value)->get_maximum_value (        \
     (value), (result)))

#define gail_test_value_set_current_value(value, new_value)  \
  (GAIL_TEST_VALUE_IFACE (value)->set_current_value (        \
     (value), (new_value)))

#endif

#endif /* __GAIL_TEST_VALUE_H__ */
