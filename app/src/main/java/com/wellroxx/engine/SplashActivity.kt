package com.wellroxx.engine

import android.content.Intent
import android.graphics.BitmapFactory
import android.os.Bundle
import android.widget.ImageView
import androidx.appcompat.app.AppCompatActivity
import androidx.lifecycle.lifecycleScope
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.delay
import kotlinx.coroutines.launch
import kotlinx.coroutines.withContext

class SplashActivity : AppCompatActivity() {
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        val iv = ImageView(this).apply {
            setBackgroundColor(0xFF0B0E14.toInt())
            scaleType = ImageView.ScaleType.FIT_CENTER
        }
        setContentView(iv)

        runCatching {
            assets.open("logo.png").use { stream ->
                iv.setImageBitmap(BitmapFactory.decodeStream(stream))
            }
        }

        lifecycleScope.launch {
            withContext(Dispatchers.IO) { delay(700) }
            startActivity(Intent(this@SplashActivity, StudioActivity::class.java))
            finish()
        }
    }
}
