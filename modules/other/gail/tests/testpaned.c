#include <string.h>
#include <stdlib.h>
#include <gtk/gtk.h>
#include <testlib.h>

static gint _test_paned (gpointer data);
static void _check_paned (AtkObject *obj);

static void _property_change_handler (AtkObject   *obj,
                                      AtkPropertyValues *values);

#define NUM_VALID_ROLES 1
static gint last_position;

static gint
test_value_get_current_int (AtkValue *obj)
{
#if ATK_CHECK_VERSION (2, 12, 0)
  gdouble value = 0.0;

  atk_value_get_value_and_text (obj, &value, NULL);

  return (gint) value;
#else
  GValue value = G_VALUE_INIT;
  gint result;

  atk_value_get_current_value (obj, &value);
  g_return_val_if_fail (G_VALUE_HOLDS_INT (&value), 0);

  result = g_value_get_int (&value);
  g_value_unset (&value);

  return result;
#endif
}

static gint
test_value_get_minimum_int (AtkValue *obj)
{
#if ATK_CHECK_VERSION (2, 12, 0)
  AtkRange *range;
  gint value = 0;

  range = atk_value_get_range (obj);
  if (range)
    {
      value = (gint) atk_range_get_lower_limit (range);
      atk_range_free (range);
    }

  return value;
#else
  GValue value = G_VALUE_INIT;
  gint result;

  atk_value_get_minimum_value (obj, &value);
  g_return_val_if_fail (G_VALUE_HOLDS_INT (&value), 0);

  result = g_value_get_int (&value);
  g_value_unset (&value);

  return result;
#endif
}

static gint
test_value_get_maximum_int (AtkValue *obj)
{
#if ATK_CHECK_VERSION (2, 12, 0)
  AtkRange *range;
  gint value = 0;

  range = atk_value_get_range (obj);
  if (range)
    {
      value = (gint) atk_range_get_upper_limit (range);
      atk_range_free (range);
    }

  return value;
#else
  GValue value = G_VALUE_INIT;
  gint result;

  atk_value_get_maximum_value (obj, &value);
  g_return_val_if_fail (G_VALUE_HOLDS_INT (&value), 0);

  result = g_value_get_int (&value);
  g_value_unset (&value);

  return result;
#endif
}

static void
test_value_set_current_int (AtkValue *obj,
                            gint      value)
{
#if ATK_CHECK_VERSION (2, 12, 0)
  atk_value_set_value (obj, value);
#else
  GValue gvalue = G_VALUE_INIT;

  g_value_init (&gvalue, G_TYPE_INT);
  g_value_set_int (&gvalue, value);
  atk_value_set_current_value (obj, &gvalue);
  g_value_unset (&gvalue);
#endif
}

static void _property_change_handler (AtkObject   *obj,
                                      AtkPropertyValues   *values)
{
  const gchar *type_name = g_type_name (G_TYPE_FROM_INSTANCE (obj));
  const gchar *name = atk_object_get_name (obj);

  g_print ("_property_change_handler: Accessible Type: %s\n",
           type_name ? type_name : "NULL");
  g_print ("_property_change_handler: Accessible name: %s\n",
           name ? name : "NULL");
  g_print ("_property_change_handler: PropertyName: %s\n",
           values->property_name ? values->property_name: "NULL");
  if (strcmp (values->property_name, "accessible-value") == 0)
  {
    int position;

    position = test_value_get_current_int (ATK_VALUE (obj));
    g_print ("Position is  %d previous position was %d\n",
             position, last_position);
    last_position = position;

    position = test_value_get_minimum_int (ATK_VALUE (obj));
    g_print ("Minimum Value is  %d\n", position);

    position = test_value_get_maximum_int (ATK_VALUE (obj));
    g_print ("Maximum Value is  %d\n", position);
  }
}

static gint _test_paned (gpointer data)
{
  AtkObject *obj = ATK_OBJECT (data);
  AtkRole role = atk_object_get_role (obj);
  static gint times = 0;

  if (role == ATK_ROLE_SPLIT_PANE)
  {
    int position;

    position = test_value_get_current_int (ATK_VALUE (obj));
    g_print ("Position is : %d\n", position);
    last_position = position;
    position *= 2;
    test_value_set_current_int (ATK_VALUE (obj), position);
    times++;
  }
  if (times < 4)
    return TRUE;
  else
    return FALSE;
}

static void _check_paned (AtkObject *obj)
{
  static gboolean done_paned = FALSE;
  AtkRole role;

  role = atk_object_get_role (obj);

  if (role == ATK_ROLE_FRAME)
  {
    AtkRole roles[NUM_VALID_ROLES];
    AtkObject *paned_obj;

    if (done_paned)
      return;

    roles[0] = ATK_ROLE_SPLIT_PANE;

    paned_obj = find_object_by_role (obj, roles, NUM_VALID_ROLES);

    if (paned_obj)
    {
      if (!done_paned)
      {
        done_paned = TRUE;
      }
      atk_object_connect_property_change_handler (paned_obj,
                   (AtkPropertyChangeHandler*) _property_change_handler);
      g_timeout_add (2000, _test_paned, paned_obj);
    }

    return;
  }
  if (role != ATK_ROLE_COMBO_BOX)
    return;
}

static void
_create_event_watcher (void)
{
  atk_add_focus_tracker (_check_paned);
}

int
gtk_module_init(gint argc, char* argv[])
{
  g_print("testpaned Module loaded\n");

  _create_event_watcher();

  return 0;
}
