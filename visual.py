import serial
import matplotlib.pyplot as plt 
from collections import deque

ser = serial.Serial('COM4', 115200)

buf_roll = deque(maxlen=200)
buf_pitch = deque(maxlen=200)
buf_yaw = deque(maxlen=200)

plt.ion()
fig, ax = plt.subplots()
ax.set_ylim([-180, 180])
ax.set_title("Drone Orientation")
ax.set_xlabel("Samples")
ax.set_ylabel("Angle (deg)")

while True:
    line = ser.readline().decode().strip()
    try:
        r, p, y = map(float, line.split())
        buf_roll.append(r)
        buf_pitch.append(p)
        buf_yaw.append(y)

        ax.clear()
        ax.plot(buf_roll, label='Roll')
        ax.plot(buf_pitch, label='Pitch')
        ax.plot(buf_yaw, label='Yaw')
        ax.set_ylim([-180, 180])
        ax.legend()
        plt.pause(0.01)

    except:
        pass