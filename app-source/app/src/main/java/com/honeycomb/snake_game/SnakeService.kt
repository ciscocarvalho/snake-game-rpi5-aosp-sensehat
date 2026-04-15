package com.honeycomb.snake_game

import android.app.*
import android.content.Intent
import android.os.*
import androidx.core.app.NotificationCompat
import kotlin.concurrent.thread
import com.honeycomb.joystick_honeycomb.IJoystick
import com.honeycomb.ledmatrix_honeycomb.ILedMatrix

class SnakeService : Service() {

    private var joystick: IJoystick? = null
    private var led: ILedMatrix? = null

    private var running = false

    private var dirX = 1
    private var dirY = 0

    private val snake = ArrayDeque<Pair<Int, Int>>()
    private var food = Pair(4, 4)

    override fun onCreate() {
        super.onCreate()
        createChannel()
        initGame()
    }

    override fun onStartCommand(intent: Intent?, flags: Int, startId: Int): Int {
        startForeground(1, createNotification("Snake running"))

        if (!running) {
            running = true
            connectDaemons()
        }

        return START_STICKY
    }

    private fun connectDaemons() {
        thread {
            val smClass = Class.forName("android.os.ServiceManager")
            val getService = smClass.getMethod("getService", String::class.java)

            val joystickBinder = getService.invoke(null, "joystick_honeycomb") as IBinder?
            val ledBinder = getService.invoke(null, "ledmatrix_honeycomb") as IBinder?

            joystick = IJoystick.Stub.asInterface(joystickBinder)
            led = ILedMatrix.Stub.asInterface(ledBinder)

            gameLoop()
        }
    }

    private fun gameLoop() {
        while (running) {
            readJoystick()
            updateGame()
            render()
            Thread.sleep(180)
        }
    }

    private fun readJoystick() {
        val state = joystick?.state ?: return

        val up = state[0] == 1
        val down = state[1] == 1
        val left = state[2] == 1
        val right = state[3] == 1

        when {
            up -> { dirX = 0; dirY = -1 }
            down -> { dirX = 0; dirY = 1 }
            left -> { dirX = -1; dirY = 0 }
            right -> { dirX = 1; dirY = 0 }
        }
    }

    private fun updateGame() {
        val head = snake.first()

        val newHead = Pair(
            (head.first + dirX + 8) % 8,
            (head.second + dirY + 8) % 8
        )

        snake.addFirst(newHead)

        if (newHead == food) {
            spawnFood()
        } else {
            snake.removeLast()
        }
    }

    private fun render() {
        led?.clear()

        snake.forEach {
            led?.setPixel(it.first, it.second, 0, 255, 0)
        }

        led?.setPixel(food.first, food.second, 255, 0, 0)
    }

    private fun spawnFood() {
        food = Pair((0..7).random(), (0..7).random())
    }

    private fun initGame() {
        snake.clear()
        snake.addFirst(Pair(3, 3))
    }

    private fun createNotification(text: String): Notification {
        return NotificationCompat.Builder(this, "snake")
            .setContentTitle("Snake Game")
            .setContentText(text)
            .setSmallIcon(android.R.drawable.ic_media_play)
            .setOngoing(true)
            .build()
    }

    private fun createChannel() {
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O) {
            val channel = NotificationChannel(
                "snake",
                "Snake Game",
                NotificationManager.IMPORTANCE_LOW
            )
            getSystemService(NotificationManager::class.java)
                .createNotificationChannel(channel)
        }
    }

    override fun onBind(intent: Intent?): IBinder? = null
}