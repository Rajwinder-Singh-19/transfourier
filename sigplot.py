import matplotlib.pyplot as plt
import numpy as np
import sys


def main(filename):
    data = np.loadtxt(filename, delimiter=",", skiprows=3)
    time = data[:, 1]
    real = data[:, 2]
    imag = data[:, 3]
    mag = data[:, 4]
    arg = data[:, 5]

    fig, ax = plt.subplots(2, 2, figsize=(15, 10))
    fig.suptitle("Signal Visualization", fontsize=16)
    ax[0, 0].plot(time, real, label="Real Part")
    ax[0, 1].plot(time, imag, label="Imaginary Part")
    ax[1, 0].plot(time, mag, label="Magnitude")
    ax[1, 1].plot(time, arg, label="Argument (rad)")
    
    ax[0, 0].set_title("Real Part vs Time")
    ax[0, 1].set_title("Imaginary Part vs Time")
    ax[1, 0].set_title("Magnitude vs Time")
    ax[1, 1].set_title("Argument vs Time")
    
    ax[0, 0].set_xlabel("Time (s)")
    ax[0, 0].set_ylabel("Amplitude")
    ax[0, 1].set_xlabel("Time (s)")
    ax[0, 1].set_ylabel("Amplitude")
    ax[1, 0].set_xlabel("Time (s)")
    ax[1, 0].set_ylabel("Magnitude")
    ax[1, 1].set_xlabel("Time (s)")
    ax[1, 1].set_ylabel("Argument (rad)") 
    ax[0, 0].grid(True)
    ax[0, 1].grid(True)
    ax[1, 0].grid(True)
    ax[1, 1].grid(True)
    plt.show()


if __name__ == "__main__":
    main(sys.argv[1])
