package com.freefire.panel;

import static org.junit.Assert.assertFalse;
import static org.junit.Assert.assertNotNull;
import static org.junit.Assert.assertTrue;

import androidx.appcompat.widget.SwitchCompat;

import org.junit.Test;
import org.junit.runner.RunWith;
import org.robolectric.Robolectric;
import org.robolectric.RobolectricTestRunner;
import org.robolectric.android.controller.ActivityController;
import org.robolectric.annotation.Config;

/**
 * Smoke tests that actually inflate the activities with the real theme and
 * resources. This is what catches the previous startup crash
 * (MaterialCardView requiring a Theme.MaterialComponents theme).
 */
@RunWith(RobolectricTestRunner.class)
@Config(sdk = 33)
public class ActivitySmokeTest {

    @Test
    public void mainActivityInflatesAndTogglesWithoutCrashing() {
        ActivityController<MainActivity> controller =
                Robolectric.buildActivity(MainActivity.class).setup();
        MainActivity activity = controller.get();

        assertNotNull(activity);
        assertFalse(activity.isFinishing());

        SwitchCompat headshot = activity.findViewById(R.id.headshot_switch);
        assertNotNull(headshot);
        headshot.setChecked(true);
        assertTrue(headshot.isChecked());
        headshot.setChecked(false);
        assertFalse(headshot.isChecked());

        assertNotNull(activity.findViewById(R.id.advanced_switch));
        assertNotNull(activity.findViewById(R.id.anti_ban_switch));
        assertNotNull(activity.findViewById(R.id.settings_button));
        assertNotNull(activity.findViewById(R.id.status_text));
    }

    @Test
    public void settingsActivityInflatesWithoutCrashing() {
        SettingsActivity activity =
                Robolectric.buildActivity(SettingsActivity.class).setup().get();

        assertNotNull(activity);
        assertFalse(activity.isFinishing());
        assertNotNull(activity.findViewById(R.id.sensitivity_seekbar));
        assertNotNull(activity.findViewById(R.id.accuracy_seekbar));
        assertNotNull(activity.findViewById(R.id.save_button));
        assertNotNull(activity.findViewById(R.id.reset_button));
    }
}
