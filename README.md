# Beat Rally 節拍回擊

站在鏡頭前，跟著音樂把光球打回去！這款單人體感節奏遊戲每局 30 秒，Arduino UNO Q 的 13 × 8 LED 點陣會跟著節拍閃爍，並同步顯示節拍貓的表情。

![星際衝刺中的節拍貓擊掌](docs/orbit.png)

## 開始遊玩

開啟本專案首頁 About 欄的遊戲網址，或下載 [單機版 HTML](docs/index.html) 後用 Chrome 或 Edge 開啟。網頁版可直接用方向鍵或點選畫面下方的按鈕。搭配鏡頭時，MediaPipe 會在瀏覽器本機追蹤掌心，影像留在裝置上。

1. 選歌和難度。第一次玩推薦〈海風漫步〉簡單模式。
2. 按「開啟鏡頭」並允許相機權限。確認綠點跟著掌心移動後，按「開始挑戰」。
3. 手停在胸前半秒，依提示往上揮、回到白圈，再往自己的左邊揮。
4. 看金色拍點，等球進圈。左路向左揮，中路向上揮，右路向右揮。

## 歌曲與玩法

| 歌曲 | 曲速 | 場景 | 普通難度 |
| --- | --- | --- | --- |
| 海風漫步 | 96 BPM | 海上木棧道 | 18 球 |
| 霓虹跑道 | 120 BPM | 霓虹城市 | 25 球 |
| 星際衝刺 | 144 BPM | 宇宙跑道 | 31 球 |

連擊 3 球後，節拍貓每局可救援一次。每連擊 5 球加 100 分，每連擊 10 球啟動 6 秒 FEVER 雙倍計分。結算會顯示命中率和等級，經驗值、配件與最高分儲存在目前的瀏覽器。

![海風漫步的待機互動](docs/beach.png)

## 用 Arduino UNO Q 玩

1. 從本專案的 Releases 下載 `Beat-Rally-UNO-Q.zip`。也能將 `uno-q/` 裡的 `app.yaml`、`assets/`、`python/`、`sketch/` 一起壓縮，讓 `app.yaml` 位於 ZIP 第一層。
2. 在 Arduino App Lab 連接 UNO Q、匯入 ZIP，按 Run。
3. 開啟 App Lab 提供的 Web UI。左上角 LED 恆亮表示已連線，右上角跟著拍子閃爍。待機時左右揮手會出現愛心，往上揮可以和節拍貓擊掌。

## 專案結構

- `docs/index.html` 是 GitHub Pages 單機版。音樂、遊戲和手掌追蹤模型都包含在檔案中。
- `uno-q/assets/index.html` 是支援實體 LED 的版本，透過 `/api/frame` 送出 104 格燈號。
- `uno-q/python/main.py` 接收並驗證燈號，再透過 Bridge 傳送給 STM32。
- `uno-q/sketch/sketch.ino` 控制板載點陣和斷線指示燈。

## 第三方元件

網頁內含 [MediaPipe Tasks Vision](https://www.npmjs.com/package/@mediapipe/tasks-vision/v/0.10.22-rc.20250304) 與 [Hand Landmarker](https://ai.google.dev/edge/mediapipe/solutions/vision/hand_landmarker)。相關授權文字收錄於 HTML 原始碼與 [第三方授權檔](THIRD-PARTY-LICENSE.txt)。
