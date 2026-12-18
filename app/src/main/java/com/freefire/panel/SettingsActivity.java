package com.freefire.panel;

import android.content.SharedPreferences;
import android.os.Bundle;
import android.widget.Button;
import android.widget.SeekBar;
import android.widget.TextView;
import android.widget.Toast;

import androidx.appcompat.app.AppCompatActivity;

public class SettingsActivity extends AppCompatActivity {
    
    private SeekBar sensitivitySeekBar;
    private SeekBar accuracySeekBar;
    private Button saveButton;
    private Button resetButton;
    private TextView sensitivityValue;
    private TextView accuracyValue;
    private SharedPreferences sharedPreferences;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_settings);
        
        initViews();
        setupListeners();
        loadSettings();
    }

    private void initViews() {
        sensitivitySeekBar = findViewById(R.id.sensitivity_seekbar);
        accuracySeekBar = findViewById(R.id.accuracy_seekbar);
        saveButton = findViewById(R.id.save_button);
        resetButton = findViewById(R.id.reset_button);
        sensitivityValue = findViewById(R.id.sensitivity_value);
        accuracyValue = findViewById(R.id.accuracy_value);
        sharedPreferences = getSharedPreferences("panel_prefs", MODE_PRIVATE);
    }

    private void setupListeners() {
        sensitivitySeekBar.setOnSeekBarChangeListener(new SeekBar.OnSeekBarChangeListener() {
            @Override
            public void onProgressChanged(SeekBar seekBar, int progress, boolean fromUser) {
                sensitivityValue.setText(String.valueOf(progress));
            }

            @Override
            public void onStartTrackingTouch(SeekBar seekBar) {}

            @Override
            public void onStopTrackingTouch(SeekBar seekBar) {}
        });

        accuracySeekBar.setOnSeekBarChangeListener(new SeekBar.OnSeekBarChangeListener() {
            @Override
            public void onProgressChanged(SeekBar seekBar, int progress, boolean fromUser) {
                accuracyValue.setText(String.valueOf(progress));
            }

            @Override
            public void onStartTrackingTouch(SeekBar seekBar) {}

            @Override
            public void onStopTrackingTouch(SeekBar seekBar) {}
        });

        saveButton.setOnClickListener(v -> saveSettings());

        resetButton.setOnClickListener(v -> {
            resetSettings();
            Toast.makeText(this, R.string.settings_reset, Toast.LENGTH_SHORT).show();
        });
    }

    private void loadSettings() {
        int sensitivity = sharedPreferences.getInt("sensitivity", 50);
        int accuracy = sharedPreferences.getInt("accuracy", 75);
        
        sensitivitySeekBar.setProgress(sensitivity);
        accuracySeekBar.setProgress(accuracy);
        sensitivityValue.setText(String.valueOf(sensitivity));
        accuracyValue.setText(String.valueOf(accuracy));
    }

    private void saveSettings() {
        SharedPreferences.Editor editor = sharedPreferences.edit();
        editor.putInt("sensitivity", sensitivitySeekBar.getProgress());
        editor.putInt("accuracy", accuracySeekBar.getProgress());
        editor.apply();
        
        Toast.makeText(this, R.string.settings_saved, Toast.LENGTH_SHORT).show();
    }

    private void resetSettings() {
        sensitivitySeekBar.setProgress(50);
        accuracySeekBar.setProgress(75);
        sensitivityValue.setText("50");
        accuracyValue.setText("75");
        
        SharedPreferences.Editor editor = sharedPreferences.edit();
        editor.putInt("sensitivity", 50);
        editor.putInt("accuracy", 75);
        editor.apply();
    }
}