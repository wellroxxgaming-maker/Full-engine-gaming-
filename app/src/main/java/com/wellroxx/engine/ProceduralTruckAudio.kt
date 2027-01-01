package com.wellroxx.engine

import android.media.AudioAttributes
import android.media.AudioFormat
import android.media.AudioTrack
import kotlin.math.PI
import kotlin.math.sin

object ProceduralTruckAudio {
    fun playToneCue(baseFreqHz: Float, durationMs: Int, pitchMultiplier: Float) {
        val sampleRate = 22050
        val count = (sampleRate * durationMs) / 1000
        val samples = ShortArray(count)
        val freq = (baseFreqHz * pitchMultiplier).coerceIn(55f, 1800f)

        for (i in 0 until count) {
            val t = i.toFloat() / sampleRate
            val env = (1f - i.toFloat() / count).coerceIn(0f, 1f)
            val wave = sin(2.0 * PI * freq * t)
            samples[i] = (wave * env * Short.MAX_VALUE * 0.35f).toInt().toShort()
        }

        val track = AudioTrack.Builder()
            .setAudioAttributes(
                AudioAttributes.Builder()
                    .setUsage(AudioAttributes.USAGE_GAME)
                    .setContentType(AudioAttributes.CONTENT_TYPE_SONIFICATION)
                    .build()
            )
            .setAudioFormat(
                AudioFormat.Builder()
                    .setEncoding(AudioFormat.ENCODING_PCM_16BIT)
                    .setSampleRate(sampleRate)
                    .setChannelMask(AudioFormat.CHANNEL_OUT_MONO)
                    .build()
            )
            .setBufferSizeInBytes(samples.size * 2)
            .setTransferMode(AudioTrack.MODE_STATIC)
            .build()

        track.write(samples, 0, samples.size)
        track.play()
    }
}
