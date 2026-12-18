package com.freefire.panel;

import android.app.Service;
import android.content.Intent;
import android.os.IBinder;
import android.util.Log;

public class HeadshotService extends Service {
    private static final String TAG = "HeadshotService";
    private boolean isEnabled = false;
    private AdvancedHeadshotDetector detector;

    @Override
    public void onCreate() {
        super.onCreate();
        Log.d(TAG, "Headshot service created");
        detector = new AdvancedHeadshotDetector(this);
    }

    @Override
    public int onStartCommand(Intent intent, int flags, int startId) {
        if (intent != null) {
            boolean enabled = intent.getBooleanExtra("enabled", false);
            isEnabled = enabled;
            
            Log.d(TAG, "Service started with enabled: " + enabled);
            
            if (enabled) {
                // Start the detection process
                detector.startDetection();
            } else {
                // Stop the detection process
                detector.stopDetection();
            }
        }
        
        return START_STICKY;
    }

    @Override
    public IBinder onBind(Intent intent) {
        return null;
    }

    @Override
    public void onDestroy() {
        super.onDestroy();
        Log.d(TAG, "Headshot service destroyed");
        if (detector != null) {
            detector.stopDetection();
        }
    }
}