import os
# 全局关闭RKNN底层日志，屏蔽stderr警告
os.environ["RKNN_LOG_LEVEL"] = "0"

import cv2
from rknnpool.rknnpool_ld import rknnPoolExecutor
from func.func_yolov8_optimize import myFunc

# 重定向标准输出，屏蔽所有中间打印，只保留最终结果
import sys
from io import StringIO

def main():
    # 捕获所有中间print，不输出到控制台
    buf = StringIO()
    sys.stdout = buf

    out_win = "output_style_full_screen"
    cap = cv2.VideoCapture("/dev/video23")
    modelPath = "/root/rknnModel/best.rknn"
    TPEs = 1

    pool = rknnPoolExecutor(
        rknnModel=modelPath,
        TPEs=TPEs,
        func=myFunc
    )

    # 预填充帧
    if cap.isOpened():
        for i in range(TPEs + 1):
            ret, frame = cap.read()
            if not ret:
                cap.release()
                pool.release()
                # 读取失败，返回0结果
                return "PLANT:0 DISEASE:0"
            pool.put(frame)

    # 读取一帧推理
    ret, frame = cap.read()
    plant_flag = 0
    disease_flag = 0
    if ret:
        pool.put(frame)
        frame_out, disease, plant, worm, flag = pool.get()
        if flag:
            plant_flag = 1 if plant else 0
            disease_flag = 1 if (disease or worm) else 0

    # 释放资源
    cap.release()
    cv2.destroyAllWindows()
    pool.release()

    # 恢复标准输出
    sys.stdout = sys.__stdout__
    # 仅打印这一行，Qt读取的唯一输出
    return f"PLANT:{plant_flag} DISEASE:{disease_flag}"

if __name__ == "__main__":
    res = main()
    # 唯一输出，无多余换行、日志
    print(res)