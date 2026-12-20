package com.freefire.panel;

import android.content.Intent;
import android.content.SharedPreferences;
import android.os.Bundle;
import android.util.Log;
import android.widget.Button;
import android.widget.TextView;
import android.widget.Toast;

import androidx.appcompat.app.AppCompatActivity;
import androidx.appcompat.widget.SwitchCompat;

public class MainActivity extends AppCompatActivity {

    private static final String TAG = "MainActivity";

    private SwitchCompat headshotSwitch;
    private SwitchCompat advancedSwitch;
    private SwitchCompat antiBanSwitch;
    private Button settingsButton;
    private TextView statusText;
    private SharedPreferences sharedPreferences;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);

        initViews();
        // Restore saved switch state before installing listeners so startup does
        // not fire toggle callbacks (and service start/stop) on its own.
        loadSettings();
        setupListeners();

        // Keep the original behavior: prepare the background service at launch.
        ensureServiceStarted();
    }

    private void ensureServiceStarted() {
        try {
            startService(new Intent(this, HeadshotService.class));
        } catch (Exception e) {
            Log.e(TAG, "Unable to pre-start HeadshotService", e);
        }
    }

    private void initViews() {
        headshotSwitch = findViewById(R.id.headshot_switch);
        advancedSwitch = findViewById(R.id.advanced_switch);
        antiBanSwitch = findViewById(R.id.anti_ban_switch);
        settingsButton = findViewById(R.id.settings_button);
        statusText = findViewById(R.id.status_text);
        sharedPreferences = getSharedPreferences("panel_prefs", MODE_PRIVATE);
    }

    private void setupListeners() {
        headshotSwitch.setOnCheckedChangeListener((buttonView, isChecked) -> {
            if (isChecked) {
                startHeadshotService();
                statusText.setText(getString(R.string.headshot_enabled));
                Toast.makeText(this, "Headshot enhancement activated", Toast.LENGTH_SHORT).show();
            } else {
                stopHeadshotService();
                statusText.setText(getString(R.string.headshot_disabled));
                Toast.makeText(this, "Headshot enhancement deactivated", Toast.LENGTH_SHORT).show();
            }
            saveSettings();
        });

        advancedSwitch.setOnCheckedChangeListener((buttonView, isChecked) -> {
            Toast.makeText(this, "Advanced mode " + (isChecked ? "enabled" : "disabled"), Toast.LENGTH_SHORT).show();
            saveSettings();
        });

        antiBanSwitch.setOnCheckedChangeListener((buttonView, isChecked) -> {
            Toast.makeText(this, "Anti-ban mode " + (isChecked ? "enabled" : "disabled"), Toast.LENGTH_SHORT).show();
            saveSettings();
        });

        settingsButton.setOnClickListener(v -> {
            Intent intent = new Intent(this, SettingsActivity.class);
            startActivity(intent);
        });
    }

    private void startHeadshotService() {
        try {
            Intent intent = new Intent(this, HeadshotService.class);
            intent.putExtra("enabled", true);
            startService(intent);
        } catch (Exception e) {
            // Some OEM firmware blocks starting services from the background.
            // Never let that crash the UI.
            Log.e(TAG, "Unable to start HeadshotService", e);
            Toast.makeText(this, "Service unavailable on this device", Toast.LENGTH_SHORT).show();
        }
    }

    private void stopHeadshotService() {
        try {
            Intent intent = new Intent(this, HeadshotService.class);
            stopService(intent);
        } catch (Exception e) {
            Log.e(TAG, "Unable to stop HeadshotService", e);
        }
    }

    private void loadSettings() {
        boolean isEnabled = sharedPreferences.getBoolean("headshot_enabled", false);
        headshotSwitch.setChecked(isEnabled);
        statusText.setText(isEnabled ? getString(R.string.headshot_enabled) : getString(R.string.headshot_disabled));

        boolean isAdvanced = sharedPreferences.getBoolean("advanced_mode", true);
        advancedSwitch.setChecked(isAdvanced);

        boolean isAntiBan = sharedPreferences.getBoolean("anti_ban_mode", true);
        antiBanSwitch.setChecked(isAntiBan);
    }

    private void saveSettings() {
        SharedPreferences.Editor editor = sharedPreferences.edit();
        editor.putBoolean("headshot_enabled", headshotSwitch.isChecked());
        editor.putBoolean("advanced_mode", advancedSwitch.isChecked());
        editor.putBoolean("anti_ban_mode", antiBanSwitch.isChecked());
        editor.apply();
    }
}
