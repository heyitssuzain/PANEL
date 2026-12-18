package com.freefire.panel;

import android.content.Intent;
import android.content.SharedPreferences;
import android.os.Bundle;
import android.view.View;
import android.widget.Button;
import android.widget.Switch;
import android.widget.TextView;
import android.widget.Toast;

import androidx.appcompat.app.AppCompatActivity;

public class MainActivity extends AppCompatActivity {

    private Switch headshotSwitch;
    private Switch advancedSwitch;
    private Switch antiBanSwitch;
    private Button settingsButton;
    private TextView statusText;
    private SharedPreferences sharedPreferences;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);

        initViews();
        setupListeners();
        loadSettings();
        
        // Start the headshot service
        startService(new Intent(this, HeadshotService.class));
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
        Intent intent = new Intent(this, HeadshotService.class);
        intent.putExtra("enabled", true);
        startService(intent);
    }

    private void stopHeadshotService() {
        Intent intent = new Intent(this, HeadshotService.class);
        intent.putExtra("enabled", false);
        stopService(intent);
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