import matplotlib.pyplot as plt
import csv
from pathlib import Path
import numpy as np

#################################################################
########################## Histogram ############################
#################################################################

data_path1 = Path(__file__).resolve().parent / "beam_pattern.txt"

fig = plt.figure(figsize=plt.figaspect(0.5))
ax = fig.add_subplot(1, 2, 1, projection='3d')

xs = []
ys = []
zs = []

with data_path1.open('r', newline='') as datafile:
    reader = csv.reader(datafile, delimiter=' ')
    for row in reader:
        xs.append(float(row[0]))
        ys.append(float(row[1]))
        zs.append(float(row[2]))

phi = np.arctan2(np.array(ys),np.array(xs))
theta = np.arccos(np.array(zs))

xedges = np.linspace(min(phi), max(phi), 20)
yedges = np.linspace(min(theta), max(theta), 20)

H,x,y  = np.histogram2d(phi, theta, bins=(xedges, yedges))

X, Y = np.mgrid[min(phi):max(phi):19j, min(theta):max(theta):19j]

print(X.size)
print(Y.size)
ax.plot_surface(X, Y, H, cmap='autumn')

ax.set_xlabel("Phi(radians)")
ax.set_ylabel("Theta(radians)")
ax.set_zlabel("Number of rays")

#################################################################
####################### Theory Pattern ##########################
#################################################################

ax2 = fig.add_subplot(1, 2, 2, projection='3d')
data_path = Path(__file__).resolve().parent / "beam_pattern_theory.txt"

zs = []

count = 0
min_x = float('inf')
max_x = float('-inf')
min_y = float('inf')
max_y = float('-inf')
with data_path.open('r', newline='') as datafile:
    reader = csv.reader(datafile, delimiter=' ')
    for row in reader:
        zs.append(float(row[0]))
        if float(row[1]) < min_x:
            min_x = float(row[1])
        if float(row[1]) > max_x:
            max_x = float(row[1])
        if float(row[2]) < min_y:
            min_y = float(row[2])
        if float(row[2]) > max_y:
            max_y = float(row[2])
        count += 1

n = int(np.sqrt(count))

#zs = 10*np.log10(np.array(zs))
zs = np.array(zs)
zs = zs.reshape(n, n)

x = np.linspace(min_x, max_x, n)
y = np.linspace(min_y, max_y, n)
X, Y = np.meshgrid(x,y)

ax2.plot_surface(X, Y, zs, cmap='autumn', cstride=2, rstride=2)

ax2.set_xlabel("Phi(radians)")
ax2.set_ylabel("Theta(radians)")
ax2.set_zlabel("Amplitude")

plt.show()