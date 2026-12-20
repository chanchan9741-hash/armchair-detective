<div align="center">

# Armchair Detective — 安楽椅子探偵ルシエン

**第1話：サービトン伯爵邸 密室殺人事件**

[한국어](../README.md) · [English](README.en.md) · **日本語**

[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=flat-square&logo=cplusplus&logoColor=white)](https://en.cppreference.com/w/cpp/20)
[![Platform](https://img.shields.io/badge/Platform-Windows%20%28Win32%20%2F%20GDI%2B%29-0078D6?style=flat-square&logo=windows&logoColor=white)](#ビルドと実行方法)
[![Languages](https://img.shields.io/badge/Languages-KO%20%7C%20EN%20%7C%20JA-D4A843?style=flat-square)](#主な特徴)
[![AI Engine](https://img.shields.io/badge/AI-Ollama%20%2B%20Offline%20Engine-2EA043?style=flat-square)](#設定ファイル-configini)
[![License](https://img.shields.io/badge/License-MIT-blue?style=flat-square)](../LICENSE)

<br>

<img src="screenshots/title_ko.jpg" alt="Armchair Detective Title Screen" width="840">

</div>

---

## ゲーム紹介

**2129年、ロニディア。**  
小雨降るシルヴィウス街。安楽椅子探偵**ルシエン**と現場を駆け回る**助手（プレイヤー）**は、サービトン伯爵**アーサー閣下殺害事件**の真相に迫ります。

1. **現場捜査（午後1時～）** — 応接室、書斎、庭園、使用人の寝室を巡り、証言と手がかりを収集します。
2. **深層推理セッション（午後5時）** — 集めた手がかりをもとにルシエンと向き合い、事件に潜む**3つの核心的な矛盾**を自由記述の文章で論証します。

> 韓国語シナリオは原作台本（`docs/대사 1.txt`）のセリフを忠実に収録しています。

---

## スクリーンショット

| 日本語 捜査手帳（人物・手がかり） | 英語 ビジュアルノベル UI |
| :---: | :---: |
| ![Japanese Casebook](screenshots/casebook_ja.jpg) | ![English Dialogue](screenshots/dialogue_en.jpg) |
| **サービトン伯爵邸 移動案内図** | **午後5時 AI / 論理推理セッション** |
| ![Manor Map](screenshots/manor_ko.jpg) | ![Deduction Session](screenshots/deduction_ko.jpg) |

<details>
<summary>韓国語（KO）会話画面のプレビュー</summary>
<div align="center">
<img src="screenshots/dialogue_ko.jpg" alt="Korean Dialogue" width="680">
</div>
</details>

---

## 主な特徴

- **ヴィクトリアン調UI & 軽量ネイティブ描画**  
  Win32 + GDI+（1280×720）で実装され、`PixelFormat32bppPARGB` 事前スケールキャッシュ、32ビット DIB バックバッファによるダブルバッファリング、アイドル時タイマースロットリング、Windows ダークタイトルバーに対応しています。
- **デュアル推理エンジン（Ollama ローカルAI + 内蔵論理エンジン）**  
  - [Ollama](https://ollama.com) が起動している場合、`deepseek-r1:8b` モデルがプレイヤーの自由記述推理をリアルタイムで判定します（起動速度を保つため午後5時セッション突入時に遅延ウォームアップ）。
  - Ollama が未インストールまたはオフラインでも、**内蔵の因果論理検証エンジン**へ自動切替され、最後まで問題なくプレイできます。
- **リアルタイム3言語切替（韓国語 / English / 日本語）**  
  タイトル画面右上またはゲーム内上部ツールバー（`KO` / `EN` / `JA`）からいつでも即座に言語を切り替えられます。フォント、文字送りSE、AIプロンプト、内蔵論理判定のすべてが3言語に対応し、`config.ini` に自動保存されます。
- **原作台本に忠実なシナリオ**  
  韓国語シナリオ（`src/storyline_ko.cpp`）は `docs/대사 1.txt` の原文をそのまま維持し、英語・日本語シナリオも完備しています。
- **快適な捜査サポート機能**  
  人物・手がかりの捜査手帳（`C` / `Tab`）、会話履歴（`L`）、伯爵邸移動図（`M`）、セーブ／ロード3スロット（`S`）、音声ON/OFF（`V`）を搭載しています。

---

## プロジェクト構成

```text
Armchair detective/
├── src/
│   ├── main.cpp             # ウィンドウ、GDI+描画、UI、状態管理、セーブ/ロード
│   ├── game_types.h         # 共通列挙型・構造体・パスヘルパー
│   ├── localization.h       # KO / EN / JA UI文字列および言語設定管理
│   ├── audio_manager.h      # BGM・効果音・文字送りSE・ミュート管理
│   ├── ai_engine.h/.cpp     # Ollama LLM連携および内蔵論理エンジンフォールバック
│   ├── storyline.h/.cpp     # 共通シナリオインターフェース・手がかりDB
│   ├── storyline_ko.cpp     # 韓国語原作シナリオ（docs/대사 1.txt 準拠）
│   ├── storyline_en.cpp     # 英語シナリオ
│   └── storyline_ja.cpp     # 日本語シナリオ
├── assets/
│   ├── backgrounds/         # 背景画像（6種）
│   ├── characters/          # キャラクター立ち絵（ルシエン表情5種を含む全10種）
│   ├── music/               # BGM（2曲）
│   └── sfx/                 # 効果音・文字送りSE（5種）
├── docs/
│   ├── 대사 1.txt           # 第1話 原作台本（韓国語）
│   ├── 대사 2_초안.txt      # 第2話 草案（韓国語）
│   ├── README.en.md         # English README
│   ├── README.ja.md         # 本ファイル
│   └── screenshots/         # README用スクリーンショット
├── config.ini               # 言語・AIエンジン設定
├── build.bat                # MinGW-w64 g++ 静的ビルドスクリプト
├── run.bat                  # 起動スクリプト（Ollamaインストール時は自動起動）
├── setup_ai.bat             # Ollama + deepseek-r1:8b 導入ウィザード（任意）
├── CMakeLists.txt           # CMake ビルド設定
└── LICENSE                  # MIT License
```

---

## ビルドと実行方法

### 動作・ビルド環境
- **OS**: Windows 10 / 11
- **コンパイラ**: MinGW-w64（`g++` C++20）または MSVC + CMake 3.20+
- *（任意）* ローカルAI推理用 [Ollama](https://ollama.com) + `deepseek-r1:8b`（空き容量 約5 GB）

### 1. ビルド

**MinGW-w64（`g++`）**
```bat
build.bat
```
成功するとルートディレクトリに静的リンク済みの `chair_sherlock.exe` が生成されます。

**CMake**
```powershell
cmake -B build
cmake --build build --config Release
```

### 2. 実行

- **`run.bat`**（Ollama導入済みならバックグラウンドサーバーを自動起動）または **`chair_sherlock.exe`** を直接実行します。
- *（任意）* ローカルLLM推理を有効にする場合は **`setup_ai.bat`** を実行するか、以下のコマンドでモデルを取得してください。
  ```powershell
  ollama pull deepseek-r1:8b
  ```
  未導入でも内蔵論理エンジンにより全ての推理パートを最後までプレイできます。

---

## 設定ファイル（`config.ini`）

| セクション | キー | 初期値 | 説明 |
| :--- | :--- | :--- | :--- |
| `[GAME_SETTINGS]` | `LANGUAGE` | `KO` | UI・シナリオ言語（`KO`, `EN`, `JA`）— ゲーム内切替時に自動保存 |
| `[AI_SETTINGS]` | `MODE` | `OLLAMA` | 推理エンジンモード |
| `[AI_SETTINGS]` | `CHAT_MODEL` | `gemma2:2b` | 補助会話用 Ollama モデル |
| `[AI_SETTINGS]` | `REASONING_MODEL` | `deepseek-r1:8b` | 午後5時推理セッション用 Ollama モデル |
| `[AI_SETTINGS]` | `OLLAMA_HOST` | `127.0.0.1` | Ollama サーバーホスト |
| `[AI_SETTINGS]` | `OLLAMA_PORT` | `11434` | Ollama サーバーポート |

---

## 操作方法

| キー / 入力 | 機能 |
| :--- | :--- |
| `Space` / `Enter` / クリック | 会話送り（文字表示中は全文を即時表示） |
| `1` ～ `6` / クリック | 選択肢の決定、場所の調査・移動 |
| `M` | 伯爵邸 移動案内図を開く／閉じる |
| `L` | 会話履歴（バックログ）を開く／閉じる |
| `C` / `Tab` | 捜査手帳（人物・手がかり）を開く／閉じる |
| `S` | セーブ／ロード画面を開く／閉じる（3スロット） |
| `V` | 音声 ON / OFF |
| `↑` / `↓` / マウスホイール | 捜査手帳・会話履歴のスクロール |
| `Esc` | 開いているポップアップを閉じる |

---

## トラブルシューティング・備考

- **Ollama なしでプレイできますか？**  
  はい。Ollama が検出されない場合は自動的に内蔵論理エンジンモードへ切り替わり、3つの推理課題すべてをクリアできます。
- **推理ログの確認**  
  推理セッション中の判定結果は、実行ファイルと同じフォルダの `ai_deduction.log` に出力されます。
- **セーブデータの保存場所**  
  セーブデータは実行ファイルと同じフォルダの `save/` ディレクトリに保存されます。

---

## ライセンス

[MIT License](../LICENSE)
