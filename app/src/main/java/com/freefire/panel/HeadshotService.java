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
        try {
            detector = new AdvancedHeadshotDetector(this);
        } catch (Throwable t) {
            Log.e(TAG, "Failed to create detector", t);
        }
    }

    @Override
    public int onStartCommand(Intent intent, int flags, int startId) {
        if (intent != null && detector != null) {
            boolean enabled = intent.getBooleanExtra("enabled", false);
            isEnabled = enabled;

            Log.d(TAG, "Service started with enabled: " + enabled);

            try {
                if (enabled) {
                    detector.startDetection();
                } else {
                    detector.stopDetection();
                }
            } catch (Throwable t) {
                Log.e(TAG, "Detector state change failed", t);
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
            try {
                detector.stopDetection();
            } catch (Throwable t) {
                Log.e(TAG, "Failed to stop detector", t);
            }
        }
    }
}
