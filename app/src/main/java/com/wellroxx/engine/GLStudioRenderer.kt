package com.wellroxx.engine

import android.opengl.GLES30
import android.opengl.GLSurfaceView
import android.opengl.Matrix
import javax.microedition.khronos.egl.EGLConfig
import javax.microedition.khronos.opengles.GL10
import kotlin.math.cos
import kotlin.math.sin

class GLStudioRenderer : GLSurfaceView.Renderer {
    @Volatile var yawDeg = 25f
    @Volatile var pitchDeg = 18f
    @Volatile var distance = 3.2f
    @Volatile var tintRgb = floatArrayOf(0.85f, 0.52f, 0.22f)

    private val projMatrix = FloatArray(16)
    private val viewMatrix = FloatArray(16)
    private val mvpMatrix = FloatArray(16)
    private var program = 0
    private var sphereVbo = 0
    private var sphereVertexCount = 0

    override fun onSurfaceCreated(gl: GL10?, config: EGLConfig?) {
        GLES30.glEnable(GLES30.GL_DEPTH_TEST)
        program = buildProgram(VS, FS)
        buildSphere(20, 28)
    }

    override fun onSurfaceChanged(gl: GL10?, width: Int, height: Int) {
        GLES30.glViewport(0, 0, width, height)
        val ratio = width.toFloat() / height.coerceAtLeast(1).toFloat()
        Matrix.perspectiveM(projMatrix, 0, 50f, ratio, 0.1f, 200f)
    }

    override fun onDrawFrame(gl: GL10?) {
        GLES30.glClearColor(0.06f, 0.07f, 0.09f, 1f)
        GLES30.glClear(GLES30.GL_COLOR_BUFFER_BIT or GLES30.GL_DEPTH_BUFFER_BIT)

        val ry = Math.toRadians(yawDeg.toDouble())
        val rp = Math.toRadians(pitchDeg.toDouble())
        val eyeX = (distance * cos(rp) * sin(ry)).toFloat()
        val eyeY = (distance * sin(rp)).toFloat()
        val eyeZ = (distance * cos(rp) * cos(ry)).toFloat()

        Matrix.setLookAtM(viewMatrix, 0, eyeX, eyeY, eyeZ, 0f, 0f, 0f, 0f, 1f, 0f)
        Matrix.multiplyMM(mvpMatrix, 0, projMatrix, 0, viewMatrix, 0)

        GLES30.glUseProgram(program)
        GLES30.glUniformMatrix4fv(GLES30.glGetUniformLocation(program, "uMVP"), 1, false, mvpMatrix, 0)
        GLES30.glUniform3fv(GLES30.glGetUniformLocation(program, "uTint"), 1, tintRgb, 0)

        GLES30.glBindBuffer(GLES30.GL_ARRAY_BUFFER, sphereVbo)
        GLES30.glEnableVertexAttribArray(0)
        GLES30.glVertexAttribPointer(0, 3, GLES30.GL_FLOAT, false, 24, 0)
        GLES30.glEnableVertexAttribArray(1)
        GLES30.glVertexAttribPointer(1, 3, GLES30.GL_FLOAT, false, 24, 12)
        GLES30.glDrawArrays(GLES30.GL_TRIANGLES, 0, sphereVertexCount)
        GLES30.glDisableVertexAttribArray(0)
        GLES30.glDisableVertexAttribArray(1)
    }

    private fun buildSphere(rings: Int, sectors: Int) {
        val verts = ArrayList<Float>()
        for (i in 0 until rings) {
            val t1 = Math.PI * i / rings
            val t2 = Math.PI * (i + 1) / rings
            for (j in 0 until sectors) {
                val p1 = 2.0 * Math.PI * j / sectors
                val p2 = 2.0 * Math.PI * (j + 1) / sectors
                fun pt(t: Double, p: Double) = floatArrayOf(
                    (sin(t) * cos(p)).toFloat(), cos(t).toFloat(), (sin(t) * sin(p)).toFloat(),
                    (sin(t) * cos(p)).toFloat(), cos(t).toFloat(), (sin(t) * sin(p)).toFloat()
                )
                val a = pt(t1, p1); val b = pt(t2, p1); val c = pt(t2, p2); val d = pt(t1, p2)
                listOf(a, b, c, a, c, d).forEach { v -> v.forEach { verts.add(it) } }
            }
        }
        sphereVertexCount = verts.size / 6
        val buf = java.nio.ByteBuffer.allocateDirect(verts.size * 4)
            .order(java.nio.ByteOrder.nativeOrder()).asFloatBuffer()
        buf.put(verts.toFloatArray()).position(0)
        val ids = IntArray(1)
        GLES30.glGenBuffers(1, ids, 0)
        sphereVbo = ids[0]
        GLES30.glBindBuffer(GLES30.GL_ARRAY_BUFFER, sphereVbo)
        GLES30.glBufferData(GLES30.GL_ARRAY_BUFFER, verts.size * 4, buf, GLES30.GL_STATIC_DRAW)
    }

    private fun buildProgram(vs: String, fs: String): Int {
        fun compile(type: Int, src: String): Int {
            val s = GLES30.glCreateShader(type)
            GLES30.glShaderSource(s, src)
            GLES30.glCompileShader(s)
            return s
        }
        val p = GLES30.glCreateProgram()
        GLES30.glAttachShader(p, compile(GLES30.GL_VERTEX_SHADER, vs))
        GLES30.glAttachShader(p, compile(GLES30.GL_FRAGMENT_SHADER, fs))
        GLES30.glLinkProgram(p)
        return p
    }

    companion object {
        private const val VS = """#version 300 es
            layout(location=0) in vec3 aPos; layout(location=1) in vec3 aNormal;
            uniform mat4 uMVP; out vec3 vNormal;
            void main(){ vNormal = normalize(aNormal); gl_Position = uMVP * vec4(aPos, 1.0); }"""
        private const val FS = """#version 300 es
            precision mediump float; in vec3 vNormal; uniform vec3 uTint; out vec4 fragColor;
            void main(){ float d = max(dot(normalize(vNormal), normalize(vec3(0.6,0.8,0.5))), 0.15); fragColor = vec4(uTint*d, 1.0); }"""
    }
}
