# 航天器仿真数据集拍摄参数说明

本文档记录当前 UE 项目中 ROOSTER1 航天器数据集的验证拍摄参数。当前目标是先得到一组可用的线性距离成像样例，再逐步扩展到批量角度、曝光、mask 和点云输出。

## 当前结论

- 拍摄对象：`ROOSTER1`
- 背景：`earth`
- 距离模式：线性距离
- 线性比例：`1 km = 3500 UE`
- 图像分辨率：`1920 x 1080`
- 相机 FOV：`6°`
- 相机朝向：始终 `LookAt` 航天器中心
- 相机初始位置：位于航天器远离地球的一侧
- 相机环绕安全规则：环绕方向限制在远离地球的外侧半球，避免相机在旋转过程中嵌入地球

## 线性距离设置

当前使用 `KmToUe = 3500`，因此 5 个距离标签对应的 UE 距离如下：

| 距离标签 | 相机到航天器距离 |
| --- | ---: |
| 10 km | 35,000 UE |
| 20 km | 70,000 UE |
| 50 km | 175,000 UE |
| 75 km | 262,500 UE |
| 100 km | 350,000 UE |

导出的 `camera.json` 中应满足：

```json
{
  "uses_image_fraction_distance": false,
  "km_to_ue": 3500,
  "fov": 6,
  "resolution": [1920, 1080]
}
```

其中 `camera_distance_ue = distance_km * km_to_ue`。

## 当前验证参数

当前验证阶段只导出每个距离的一个方位角样例：

- `theta = 90°`
- `phi = 0°`
- `exposure = B`
- `distance = [10, 20, 50, 75, 100] km`
- 输出格式：PNG

输出目录示例：

```text
Saved/DatasetTest/earth/ROOSTER1_10/full_image/
Saved/DatasetTest/earth/ROOSTER1_20/full_image/
Saved/DatasetTest/earth/ROOSTER1_50/full_image/
Saved/DatasetTest/earth/ROOSTER1_75/full_image/
Saved/DatasetTest/earth/ROOSTER1_100/full_image/
```

## UE 中运行参数脚本

在 UE 底部命令行运行：

```text
py "F:/epicUE/project/earth/Scripts/set_dataset_capture_10km_params.py"
```

该脚本会设置：

```text
DistanceKmLabels = [10, 20, 50, 75, 100]
KmToUe = 3500
Resolution = 1920 x 1080
FovDegrees = 6
LateralViewStrength = 0.9
PhiDegrees = [0]
bUseImageFractionDistances = false
```

然后选中 `DatasetCaptureManager`，点击 `Generate Minimal Rgb Dataset` 生成验证图。

## 后续扩展

当前只验证 RGB 图和线性距离关系。后续需要继续补充：

- `phi = 0-350°`，间隔 10°
- `theta = 30, 60, 90, 120, 150°`
- 曝光 `A/B/C`
- `earth` 与 `noearth` 两类背景
- 部件级 mask 输出
- `camera.json` 批量记录
- 点云 PLY 文件

当前参数是验证阶段的第一版稳定基准；如果后续发现 100 km 目标仍过小，可以优先调整 `FOV` 或分辨率，而不是破坏线性距离关系。
