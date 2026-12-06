import sys
import matplotlib.pyplot as plt
from matplotlib.widgets import Button
import numpy as np

path = sys.argv[1] if len(sys.argv) > 1 else "samples.csv"


def load_cycle():
    y = np.loadtxt(path, delimiter=",").ravel()
    zc = np.where((y[:-1] <= 0) & (y[1:] > 0))[0]
    return y[zc[0] : zc[1] + 1] if len(zc) >= 2 else y


fig, ax = plt.subplots(facecolor="white")
ax.set_facecolor("white")
plt.subplots_adjust(bottom=0.2)
(line,) = ax.plot(load_cycle(), color="blue")


def reload(_):
    y = load_cycle()
    line.set_data(np.arange(len(y)), y)
    ax.relim()
    ax.autoscale_view()
    fig.canvas.draw_idle()


btn = Button(plt.axes([0.42, 0.05, 0.16, 0.075]), "Reload")
btn.on_clicked(reload)
plt.show()