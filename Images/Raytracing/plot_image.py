import matplotlib.pyplot as plt
import numpy as np
import csv
from mpl_toolkits.mplot3d.art3d import Poly3DCollection

min_x = 0
max_x = 2000
min_y = 0
max_y = 2000

fig = plt.figure(figsize=plt.figaspect(0.5))
ax = fig.add_subplot(2, 2, 1, projection='3d')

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
             
ax.set_zlim3d(0, 400) 
ax.set_ylim3d(min_x, max_x)
ax.set_xlim3d(min_y, max_y)   
       
ax.set_xlabel(r'$X$')
ax.set_ylabel(r'$Y$')
ax.set_zlabel(r'$Z$')


with open("./Images/Raytracing/image_raw.txt", 'r', newline='') as f:
    reader = csv.reader(f, delimiter=' ')
    l = [[float(num) for num in line] for line in reader]

RAW = np.array(l)

with open("./Images/Raytracing/image_raw_matched_filter.txt", 'r', newline='') as f:
    reader = csv.reader(f, delimiter=' ')
    l = [[float(num) for num in line] for line in reader]

CONV = np.array(l)

with open("./Images/Raytracing/image_synthesis.txt", 'r', newline='') as f:
    reader = csv.reader(f, delimiter=' ')
    l = [[float(num) for num in line] for line in reader]
    
Syn = np.array(l)

n_samples_receiver = 300
n_samples_chirp = 99
sampling = 1e6
time_begin_chirp = 0
time_begin_receiver = 1e-6
pos_initial_x_transmitter = -1000
pos_initial_y_transmitter = 0
pos_initial_z_transmitter = 10000
size_steps = 5
n_steps = 400

c = 3*1e8

n_samples_convolution = n_samples_receiver + n_samples_chirp
time_end_receiver = time_begin_receiver + n_samples_receiver/sampling
time_begin_conv = time_begin_receiver + time_begin_chirp
time_end_conv = time_begin_conv + n_samples_convolution/sampling

min_dist_trans = time_begin_receiver*c/2
max_dist_trans = time_end_receiver*c/2

pos_end_transmitter = pos_initial_y_transmitter + n_steps*size_steps

#ax2 = fig.add_subplot(2, 2, 2, projection='3d')
#ax3 = fig.add_subplot(2, 2, 3, projection='3d')
#ax4 = fig.add_subplot(2, 2, 4, projection='3d')

ax2 = fig.add_subplot(2, 2, 2)
ax3 = fig.add_subplot(2, 2, 3)
ax4 = fig.add_subplot(2, 2, 4)

#x1 = np.linspace(min_dist_trans, max_dist_trans, n_samples_receiver)
#y1 = np.linspace(pos_initial_y_transmitter,pos_end_transmitter, n_steps)
#X1, Y1 = np.meshgrid(x1,y1)
ax2.imshow(RAW,extent=(0,2000,0,2000))

#ax2.plot_surface(X1, Y1, RAW, cmap='autumn', cstride=2, rstride=2)
#ax2.set_xlabel("x(meters)")
#ax2.set_ylabel("y(meters)")
#ax2.set_zlabel("Amplitude")

#min_dist_trans_conv = time_begin_conv*c/2
#max_dist_trans_conv = time_end_conv*c/2

#x2 = np.linspace(min_dist_trans_conv, max_dist_trans_conv, n_samples_convolution)
#y2 = np.linspace(pos_initial_y_transmitter,pos_end_transmitter, n_steps)
#X2, Y2 = np.meshgrid(x2,y2)
ax3.imshow(CONV,extent=(0,2000,0,2000))

#ax3.plot_surface(X2, Y2, CONV, cmap='autumn', cstride=2, rstride=2)
#ax3.set_xlabel("x(meters)")
#ax3.set_ylabel("y(meters)")
#ax3.set_zlabel("Amplitude")

#x3 = np.linspace(min_dist_trans_conv, max_dist_trans_conv, n_samples_convolution)
#y3 = np.linspace(pos_initial_y_transmitter,pos_end_transmitter, n_steps)
#X3, Y3 = np.meshgrid(x3,y3)
ax4.imshow(Syn,extent=(0,2000,0,2000))
#ax4.plot_surface(X3, Y3, Syn, cmap='autumn', cstride=2, rstride=2)
#ax4.set_xlabel("x(meters)")
#ax4.set_ylabel("y(meters)")
#ax4.set_zlabel("Amplitude")

plt.show()