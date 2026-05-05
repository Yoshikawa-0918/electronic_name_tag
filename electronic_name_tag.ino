
#include <SPI.h>
#include <SD.h>
#include <M5Unified.h>  // M5製品関連のAPIを提供
#include <M5GFX.h>  // M5Stack製品のディスプレイデバイスの操作を行うAPIを提供

// ピン定義　CS:制御対象選択ピン SCK,MOSI,MISO:SPI通信用ピン
#define SD_SPI_CS_PIN   47
#define SD_SPI_SCK_PIN  39
#define SD_SPI_MOSI_PIN 38
#define SD_SPI_MISO_PIN 40

// M5GFXのインスタンス
M5GFX display;


// --------------------------------------------------
// 初期化処理
// --------------------------------------------------
void setup(void)
{
  // M5GFXによる初期化
  display.begin();

  // 画面の描画モード設定
  display.setEpdMode(epd_mode_t::epd_quality);

  // 画面の向きを設定
  display.setRotation(2);

  // SPI通信の開始
  SPI.begin(SD_SPI_SCK_PIN, SD_SPI_MISO_PIN, SD_SPI_MOSI_PIN, SD_SPI_CS_PIN);

  // SDカードのマウント処理 (セレクト信号、通信バス(SPI)、通信速度)
  if (SD.begin(SD_SPI_CS_PIN, SPI, 25000000)) {
    display.print("\n SD card detected\n");
  } else {
    display.print("\n SD card not detected\n");
    return;
  }
  delay(1000);

  // 表示クリア
  display.clear();
  delay(1000);

  // レイアウト設定
  int width = display.width();
  int centerX = width / 2;
  int margin = 20;

  // 1. 外枠 (上下左右20pxのマージン)
  display.drawRect(margin, margin, width - (margin * 2), display.height() - (margin * 2), TFT_BLACK);

  // 2. 自画像 (profile.png)
  // X座標は画面真ん中-画像半分の横幅
  display.drawPngFile(SD, "/profile.png", centerX - 80, margin+80);

  // 3. 区切り線（上）
  display.drawFastHLine(margin + 50, 350, width - (margin + 50) * 2, TFT_SILVER);

  // 4. テキストセクション
  display.setTextDatum(middle_center); // 中央揃えに設定

  // ふりがな
  display.setFont(&fonts::lgfxJapanGothic_32);
  display.drawString("よしかわ　ふうま", centerX, 400);

  // 名前
  display.setFont(&fonts::lgfxJapanGothic_40); 
  display.setTextSize(1.6); // 40 * 1.6 = 64px相当
  display.drawString("吉川 楓馬", centerX, 470);
  display.setTextSize(1.0); // サイズを戻す

  // 役職
  display.setFont(&fonts::lgfxJapanGothic_20);
  display.drawString("Application Engineer", centerX, 530);

  // 区切り線（下）
  display.drawFastHLine(margin + 50, 570, width - (margin + 50) * 2, TFT_SILVER);

  // 5. QRコードセクション
  int qrY = 670;
  int qrSize = 180;
  int labelY = 650;
  int twitterQRScale = 1.15;

  // Github
  display.drawString("Github", centerX / 2, labelY);
  display.drawPngFile(SD, "/github.png", (centerX / 2) - (qrSize / 2), qrY);

  // X (Twitter)
  display.drawString("X(旧Twitter)", centerX + (centerX / 2), labelY);
  display.drawPngFile(SD, "/twitter.png", (centerX + (centerX / 2)) - (qrSize / 2), qrY, 0, 0, 0, 0, twitterQRScale, twitterQRScale); // 若干画像が小さかったので拡大
}

// --------------------------------------------------
// メインループ
// --------------------------------------------------
void loop(void)
{
}

