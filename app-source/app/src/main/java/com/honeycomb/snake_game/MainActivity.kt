package com.honeycomb.snake_game

import android.content.Intent
import android.os.Bundle
import androidx.appcompat.app.AppCompatActivity
import androidx.core.content.ContextCompat

class MainActivity : AppCompatActivity() {

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        startService()
    }

    private fun startService() {
        val intent = Intent(this, SnakeService::class.java)
        ContextCompat.startForegroundService(this, intent)
    }
}