import sensor
import csi
import image
from machine import UART, Pin
import struct
import time

# 图像尺寸
IMG_W = 160
IMG_H = 120

# 动态 ROI 在矩形四周扩展的距离
ROI_MARGIN_X = 40
ROI_MARGIN_Y = 25

# 连续多少帧找不到矩形后，恢复全图搜索
LOST_RESET_COUNT = 5

sensor.reset()
sensor.set_pixformat(csi.GRAYSCALE)
sensor.set_framesize(csi.QQVGA)  # 160 × 120
sensor.skip_frames(200)
sensor.set_auto_exposure(False, exposure_us=5000)

# 初始时搜索整张图像
Range = (0, 0, IMG_W, IMG_H)

p = Pin("P4", Pin.OUT)
uart = UART(3, baudrate=115200)

lost_count = 0

while True:
    img = sensor.snapshot()

    # 只在当前动态 ROI 中寻找矩形
    rect_list = img.find_rects(
        roi=Range,
        threshold=10000
    )

    if rect_list:
        lost_count = 0

        # 获取检测到的第一个矩形
        r = rect_list[0]

        # 某些固件中需要使用 r.x()、r.y()、r.w()、r.h()
        rx = r.x
        ry = r.y
        rw = r.w
        rh = r.h

        # 计算矩形中心点
        cx = rx + rw // 2
        cy = ry + rh // 2

        # 计算中心相对于画面中心的偏差
        dx = 80 - cx
        dy = 60 - cy

        # 帧格式：
        # 0x2C + dx(int16) + dy(int16) + 0x5B
        data_packet = struct.pack(
            "<BhhB",
            0x2C,
            dx,
            dy,
            0x5B
        )

        uart.write(data_packet)

        # =====================================================
        # 根据本帧检测到的矩形，生成下一帧使用的动态 ROI
        # =====================================================

        # ROI 左上角
        roi_x = rx - ROI_MARGIN_X
        roi_y = ry - ROI_MARGIN_Y

        # ROI 右下角
        roi_x2 = rx + rw + ROI_MARGIN_X
        roi_y2 = ry + rh + ROI_MARGIN_Y

        # 左上角不能小于 0
        if roi_x < 0:
            roi_x = 0

        if roi_y < 0:
            roi_y = 0

        # 右下角不能超过图像边界
        if roi_x2 > IMG_W:
            roi_x2 = IMG_W

        if roi_y2 > IMG_H:
            roi_y2 = IMG_H

        # 转换为 OpenMV ROI 格式：(x, y, w, h)
        roi_w = roi_x2 - roi_x
        roi_h = roi_y2 - roi_y

        Range = (
            int(roi_x),
            int(roi_y),
            int(roi_w),
            int(roi_h)
        )

        # 绮制检测结果
        img.draw_rectangle((rx, ry, rw, rh))
        img.draw_cross((cx, cy))

        # 绘制下一帧使用的动态 ROI，方便调试
        img.draw_rectangle(Range)

        print(
            "rect:",
            (rx, ry, rw, rh),
            "center:",
            (cx, cy),
            "dx dy:",
            (dx, dy),
            "ROI:",
            Range
        )

    else:
        # 当前 ROI 内没有发现矩形
        lost_count += 1

        # 暂时保留原来的 ROI，允许偶尔漏检
        if lost_count >= LOST_RESET_COUNT:
            # 连续多帧没有检测到矩形，恢复全图搜索
            Range = (0, 0, IMG_W, IMG_H)
            lost_count = 0
            print("Target lost, reset to full image")

        # 绘制当前搜索区域
        img.draw_rectangle(Range)