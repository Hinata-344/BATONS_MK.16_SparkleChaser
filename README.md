# BATONS MK.16 — SparkleChaser

光を追いかけ、音と揺れに声(ブザー)で反応するロボット。

<img src="images/main.jpg" width="420" alt="MK.16">

- 資料の日付: 2023-06-17
- 作者: 三好陽向 (Hinata Miyoshi)

## 概要

- 左右の光センサー(CdS)の差で光の方向へ移動
- 大きな音にびっくりする
- 揺らすと反応(ジャイロ)
- シリアル通信からの操作モードもあり

## ハードウェア

| 項目 | 内容 |
|---|---|
| マイク | A0 |
| 光センサー(CdS) | 右 A1 / 左 A2 |
| ブザー | D3 |
| モーター制御 | D10 / D9 / D5 / D6 |
| 6軸センサー | I2C 0x68 |

## プログラム

- [`firmware/SparkleChaser/SparkleChaser.ino`](firmware/SparkleChaser/SparkleChaser.ino) — 光追従・音と揺れへの反応

使用ライブラリ: Wire

Pagesで保管していたコードを `.ino` に書き出したもの。再ビルドは未確認。

## 3Dモデル

- [`models/SparkleChaser.stl`](models/SparkleChaser.stl)

## ギャラリー

<img src="images/01.jpg" width="420">
<img src="images/02.jpg" width="420">
<img src="images/03.jpg" width="420">
<img src="images/04.jpg" width="420">

## BATONSシリーズ

[MK.1](https://github.com/Hinata-344/BATONS_MK.1_FOS) / [MK.2](https://github.com/Hinata-344/BATONS_MK.2) / [MK.3](https://github.com/Hinata-344/BATONS_MK.3_MAICR) / [MK.4](https://github.com/Hinata-344/BATONS_MK.4_QWPR) / [MK.5](https://github.com/Hinata-344/BATONS_MK.5_Tricycle) / [MK.6](https://github.com/Hinata-344/BATONS_MK.6_QuickBlast) / [MK.7](https://github.com/Hinata-344/BATONS_MK.7_RhinoBike) / [MK.8](https://github.com/Hinata-344/BATONS_MK.8_BigLion) / [MK.9](https://github.com/Hinata-344/BATONS_MK.9_TankGun) / [MK.10](https://github.com/Hinata-344/BATONS_MK.10_WildRush) / [MK.11](https://github.com/Hinata-344/BATONS_MK.11_Diablo) / [MK.12](https://github.com/Hinata-344/BATONS_MK.12_Advance) / [MK.13](https://github.com/Hinata-344/BATONS_MK.13_TinyCompanion) / [MK.14](https://github.com/Hinata-344/BATONS_MK.14_Tony2) / [MK.15](https://github.com/Hinata-344/BATONS_MK.15_RollingShell) / **MK.16** / [MK.17](https://github.com/Hinata-344/BATONS_MK.17_Beak) / [MK.18](https://github.com/Hinata-344/BATONS_MK.18_Gobbler) / [MK.19](https://github.com/Hinata-344/BATONS_MK.19)
