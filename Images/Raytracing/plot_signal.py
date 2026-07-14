import matplotlib.pyplot as plt
import csv
from pathlib import Path
from matplotlib import cm
from matplotlib.colors import LightSource
import numpy as np

data_path = Path(__file__).resolve().parent / "chirp.txt"
#data_path = Path(__file__).resolve().parent / "signal_received.txt"
#data_path = Path(__file__).resolve().parent / "matched_filter.txt"

real = []
imag = []
time = []
with data_path.open('r', newline='') as datafile:
    reader = csv.reader(datafile, delimiter=' ')
    for row in reader:
        time.append(float(row[0]))
        real.append(float(row[1]))
        imag.append(float(row[2]))

real = np.array(real)
imag = np.array(imag)

print(len(real))

fig, axes = plt.subplots(3, 1, figsize=(10, 6), sharex=True)
axes[0].plot(time, real, color='tab:blue')
axes[0].set_title('Real Part')
axes[0].set_xlabel('Time(s)')
axes[0].set_ylabel('Amplitude')
axes[0].grid(True)

axes[1].plot(time, imag, color='tab:orange')
axes[1].set_title('Imaginary Part')
axes[1].set_xlabel('Time(s)')
axes[1].set_ylabel('Amplitude')
axes[1].grid(True)

abs = np.sqrt(real**2 + imag**2)
axes[2].plot(time, abs, color='tab:green')
axes[2].set_title('Absolute value')
axes[2].set_xlabel('Time(s)')
axes[2].set_ylabel('Amplitude')
axes[2].grid(True)

fig.tight_layout()
plt.show()