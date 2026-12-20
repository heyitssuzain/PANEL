package com.freefire.panel;

import android.app.Application;
import android.util.Log;

import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;
import java.io.StringWriter;
import java.text.SimpleDateFormat;
import java.util.Date;
import java.util.Locale;

/**
 * Main application class for the Free Fire Headshot Panel.
 */
public class PanelApplication extends Application {
    private static final String TAG = "PanelApplication";

    @Override
    public void onCreate() {
        super.onCreate();
        installCrashHandler();
        Log.d(TAG, "Panel application created");

        // Initialize any global components here
        initializePanel();
    }

    /**
     * Initialize the panel components
     */
    private void initializePanel() {
        Log.d(TAG, "Initializing panel components");
        // In a real implementation, this would:
        // - Set up global settings
        // - Initialize detection systems
        // - Configure anti-ban algorithms
        // - Prepare for service startup
    }

    /**
     * Records any uncaught exception to a file before delegating to the
     * platform handler, so crashes can be diagnosed without a connected PC.
     */
    private void installCrashHandler() {
        final Thread.UncaughtExceptionHandler previous =
                Thread.getDefaultUncaughtExceptionHandler();
        Thread.setDefaultUncaughtExceptionHandler((thread, throwable) -> {
            Log.e(TAG, "Uncaught exception on thread " + thread.getName(), throwable);
            writeCrashLog(throwable);
            if (previous != null) {
                previous.uncaughtException(thread, throwable);
            }
        });
    }

    private void writeCrashLog(Throwable throwable) {
        try {
            StringWriter sw = new StringWriter();
            PrintWriter pw = new PrintWriter(sw);
            pw.println(new SimpleDateFormat("yyyy-MM-dd HH:mm:ss", Locale.US).format(new Date()));
            throwable.printStackTrace(pw);
            pw.flush();

            File dir = getExternalFilesDir(null);
            if (dir == null) {
                dir = getFilesDir();
            }
            File logFile = new File(dir, "last_crash.txt");
            FileWriter writer = new FileWriter(logFile, false);
            writer.write(sw.toString());
            writer.close();
        } catch (Throwable ignored) {
            // Crash logging must never itself crash the app.
        }
    }
}
