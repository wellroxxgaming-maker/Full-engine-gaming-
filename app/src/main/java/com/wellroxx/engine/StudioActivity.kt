package com.wellroxx.engine

import android.app.ActivityManager
import android.net.Uri
import android.opengl.GLSurfaceView
import android.os.Bundle
import android.view.MotionEvent
import android.widget.Button
import android.widget.TextView
import androidx.activity.result.contract.ActivityResultContracts
import androidx.appcompat.app.AppCompatActivity
import java.io.File
import java.io.FileOutputStream

object NativeEngineBridge {
    init { System.loadLibrary("wellroxx_engine") }
    external fun initEngine(assetManager: android.content.res.AssetManager, availRamBytes: Long, shaderProfile: Int)
    external fun touchCabin(u: Float, v: Float): Int
    external fun stepSim(dt: Float, steer: Float, throttle: Float, brake: Float, gear: Int): Float
    external fun enginePitchFactor(): Float
    external fun triggerAudioCue(cueId: Int)
    external fun applyAsset(id: String, svg: String, texPath: String, hue: Float, stage: Int, lang: String)
}

class StudioActivity : AppCompatActivity() {

    private var gear = 0
    private var stage = 1
    private var shaderProfile = 0
    private var lang = "ml"
    private var texPath = ""
    private lateinit var tvStatus: TextView
    private val renderer = GLStudioRenderer()

    private val pickAsset = registerForActivityResult(ActivityResultContracts.GetContent()) { uri: Uri? ->
        uri ?: return@registerForActivityResult
        val out = File(File(filesDir, "pbr_imports").apply { mkdirs() }, "custom_asset.bin")
        runCatching {
            contentResolver.openInputStream(uri)?.use { inp ->
                FileOutputStream(out).use { outStream -> inp.copyTo(outStream) }
            }
            texPath = out.absolutePath
            NativeEngineBridge.applyAsset("custom_pbr", "M0,0 L100,0 L100,100 Z", texPath, 24f, stage, lang)
            tvStatus.text = "Imported PBR/SVG -> Stage $stage ($lang)"
        }
    }

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        setContentView(R.layout.activity_studio_beta)

        val memInfo = ActivityManager.MemoryInfo()
        getSystemService(ActivityManager::class.java)?.getMemoryInfo(memInfo)
        NativeEngineBridge.initEngine(assets, memInfo.availMem, shaderProfile)

        tvStatus = findViewById(R.id.tvStatus)
        val glView = findViewById<GLSurfaceView>(R.id.viewport)
        glView.setEGLContextClientVersion(3)
        glView.setRenderer(renderer)

        var prevX = 0f
        var prevY = 0f
        glView.setOnTouchListener { v, ev ->
            when (ev.action) {
                MotionEvent.ACTION_DOWN -> {
                    prevX = ev.x; prevY = ev.y
                    if (v.width > 0 && v.height > 0) {
                        val hit = NativeEngineBridge.touchCabin(ev.x / v.width, ev.y / v.height)
                        if (hit > 0) {
                            ProceduralTruckAudio.playToneCue(190f, 120, NativeEngineBridge.enginePitchFactor())
                            tvStatus.text = "Cabin Switch #$hit | Gear $gear"
                        }
                    }
                }
                MotionEvent.ACTION_MOVE -> {
                    renderer.yawDeg += (ev.x - prevX) * 0.4f
                    renderer.pitchDeg = (renderer.pitchDeg + (ev.y - prevY) * 0.4f).coerceIn(-85f, 85f)
                    prevX = ev.x; prevY = ev.y
                }
            }
            true
        }

        findViewById<Button>(R.id.btnImport).setOnClickListener { pickAsset.launch("*/*") }
        findViewById<Button>(R.id.btnShaderCycle).setOnClickListener {
            shaderProfile = (shaderProfile + 1) % 3
            stage = (stage % 5) + 1
            lang = when (lang) { "ml" -> "en"; "en" -> "pt"; "pt" -> "zh"; else -> "ml" }
            renderer.tintRgb = when (shaderProfile) {
                0 -> floatArrayOf(0.85f, 0.52f, 0.22f)
                1 -> floatArrayOf(0.25f, 0.72f, 0.92f)
                else -> floatArrayOf(0.95f, 0.85f, 0.35f)
            }
            NativeEngineBridge.applyAsset("slot", "", texPath, 140f, stage, lang)
            tvStatus.text = "Tier $shaderProfile | Stage $stage | Lang $lang"
        }
        findViewById<Button>(R.id.btnHornBrake).setOnClickListener {
            NativeEngineBridge.triggerAudioCue(2)
            ProceduralTruckAudio.playToneCue(310f, 220, 1.0f)
            tvStatus.text = "Air Horn / Brake Cue"
        }
        findViewById<Button>(R.id.btnGearAccel).setOnClickListener {
            gear = (gear + 1).coerceAtMost(12)
            val spd = NativeEngineBridge.stepSim(0.05f, 0f, 0.85f, 0f, gear)
            val pitch = NativeEngineBridge.enginePitchFactor()
            ProceduralTruckAudio.playToneCue(110f, 160, pitch)
            tvStatus.text = "Gear $gear | ${"%.1f".format(spd)} km/h"
        }
    }
}
