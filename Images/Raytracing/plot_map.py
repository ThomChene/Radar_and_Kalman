import matplotlib.pyplot as plt
import numpy as np
import csv
from mpl_toolkits.mplot3d.art3d import Poly3DCollection

ax = plt.figure().add_subplot(projection='3d')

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
            ax.add_collection3d(poly)
            
        if ROWS[0] == "Ray":
            vertices = [float(n) for n in ROWS[2:-1]]
            array = np.array(vertices) 
            new_array = array.reshape(int(len(array)/3),3).T
            ax.plot(new_array[0],new_array[1],new_array[2],color[int(ROWS[1])%3])
            
     
ax.set_zlim3d(0, 400) 
ax.set_ylim3d(0, 2000)
ax.set_xlim3d(0, 2000)   
       
ax.set_xlabel(r'$X$')
ax.set_ylabel(r'$Y$')
ax.set_zlabel(r'$Z$')

plt.show()