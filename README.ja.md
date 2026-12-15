# SumatraPDF 改造版（3.6.1 ベース）

日本語 | [English](README.md)

公式の SumatraPDF 3.6.1（タグ `3.6.1rel`）に、次の改造を加えたソースです。
変更点の一覧は `custom-changes.patch`（`git diff` でも確認できます）にあります。
ビルド済みの 64bit 版 exe は [Releases](https://github.com/Niwatori1202/SumatraPDF-custom/releases) からダウンロードできます。

## 改造内容
1. **滑らかなスクロール**（`src/Canvas.cpp`）
   - 画面の更新タイミング（DwmFlush）に合わせて描画するので、165Hz のモニターでも滑らかに動く
   - 減速が穏やかなイーズアウト（`kSmoothScrollDurationMs = 180`）
   - ホイール1回あたり約 100px 動く（`kWheelLineDy = 33`。矢印キーは元の 16px のまま）
   - 設定ファイルで `SmoothScroll = true` にしておく必要がある
2. **式番号のプレビュー**（`src/Canvas.cpp`、`src/EngineMupdf.cpp`）
   - hyperref のリンク（例: 「(2.35)」）にカーソルを乗せると、リンク先の式をポップアップで表示する
   - 表示までの待ち時間は `kLinkPreviewDelayMs = 250`

## ビルド方法
Visual Studio 2022（C++ ツール）が必要です。PowerShell で次を実行します。

```powershell
$vs = & "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe" -latest -property installationPath
& "$vs\MSBuild\Current\Bin\amd64\MSBuild.exe" vs2022\SumatraPDF.vcxproj /p:Configuration=Release /p:Platform=x64 /m
```

完成した `out\rel64\SumatraPDF.exe` で `%LOCALAPPDATA%\SumatraPDF\SumatraPDF.exe` を置き換えます
（SumatraPDF を閉じてから置き換えてください）。初回のビルドは 10 分ほどかかります。

## 上書き防止
- winget の自動更新の対象から外している：`winget pin add --id SumatraPDF.SumatraPDF`（解除するには `winget pin remove`）
- 設定ファイルで `CheckForUpdates = false` にしている

## 元に戻すには
`%LOCALAPPDATA%\SumatraPDF\SumatraPDF-3.6.1-original.exe` を `SumatraPDF.exe` にリネームする。

## ライセンス
SumatraPDF は (A)GPLv3（一部は BSD）です（元の README は [README.upstream.md](README.upstream.md)）。この改造も同じライセンスです。
