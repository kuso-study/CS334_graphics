import imageio as imageio
import glob

files = sorted(glob.glob("cam_mid*.tiff"))

with imageio.get_writer("output.mp4", fps=30) as writer:
    for f in files:
        img = imageio.imread(f)
        writer.append_data(img)
