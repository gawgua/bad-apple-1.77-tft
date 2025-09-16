import cv2
import numpy as np
import sys

TFT_WIDTH = 160
TFT_HEIGHT = 128
FRAMERATE_DIV = 2 # take every nth frame, 0 to disable

"""
Convert a video to a bitmap suitable for the TFT display.
Usage: python convert.py input.mp4 output.bin
"""
video_path = sys.argv[1]
output_path = sys.argv[2]
cap = cv2.VideoCapture(video_path)

out = open(output_path, "wb")
frame_cnt = 0
while True:
	ret, frame = cap.read()
	if not ret: # read until no frames are left
		break
	
	# half the frames
	frame_cnt += 1
	if FRAMERATE_DIV != 0 and frame_cnt % FRAMERATE_DIV != 0:
		continue
	
	frame = cv2.resize(frame, (TFT_WIDTH, TFT_HEIGHT)) # resize frame to fit TFT screen
	frame = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY) # convert BGR to black/white

	_, frame = cv2.threshold(frame, 95, 1, cv2.THRESH_BINARY) # 1 if above 128 else 0
	out.write(np.packbits(frame).tobytes()) # pack bits into bytes and write to file

out.close()
cap.release()
