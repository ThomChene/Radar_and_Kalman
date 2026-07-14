import matplotlib.pyplot as plt
import csv
from pathlib import Path
from matplotlib import cm
from matplotlib.colors import LightSource
import numpy as np
from mpl_toolkits.mplot3d.art3d import Poly3DCollection

fig = plt.figure(figsize=plt.figaspect(0.5))
ax = fig.add_subplot(1, 3, 1)
ax2 = fig.add_subplot(1, 3, 2)

with open("./Images/Raytracing/image_synthesis0.txt", 'r', newline='') as f:
    reader = csv.reader(f, delimiter=' ')
    l = [[float(num) for num in line] for line in reader]
Syn0 = np.array(l)

with open("./Images/Raytracing/image_synthesis2.txt", 'r', newline='') as f:
    reader = csv.reader(f, delimiter=' ')
    l = [[float(num) for num in line] for line in reader]
Syn1 = np.array(l)

ax.imshow(Syn0,extent=[0, 2000, 0, 2000])
ax2.imshow(Syn1,extent=[0, 2000, 0, 2000])


ax3 = fig.add_subplot(1, 3, 3,projection='3d')

with open("./Images/Raytracing/city.txt", 'r') as datafile:
    plotting = csv.reader(datafile, delimiter=' ')
    color = ['r','g','b']
    for ROWS in plotting:
        if ROWS[0] == "Object" or ROWS[0] == "Transmitter" or ROWS[0] == "Receiver":
            vertices = [float(n) for n in ROWS[1:-1]]
            array = np.array(vertices)
            new_array = array.reshape(int(len(array)/12),4,3)
            if ROWS[0] == "Object":
                poly = Poly3DCollection(new_array, alpha=0.2,facecolor ='b')
            if ROWS[0] == "Transmitter":
                poly = Poly3DCollection(new_array, alpha=0.5,facecolor ='g')
            if ROWS[0] == "Receiver":
                poly = Poly3DCollection(new_array, alpha=0.5,facecolor ='r')
            ax3.add_collection3d(poly)
             
ax3.set_zlim3d(0, 400) 
ax3.set_ylim3d(0, 2000)
ax3.set_xlim3d(0, 2000)

ax3.set_xlabel(r'$X$')
ax3.set_ylabel(r'$Y$')
ax3.set_zlabel(r'$Z$')

plt.show()