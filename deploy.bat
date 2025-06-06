@echo off
set QT_DIR=D:/QT/5.15.0/mingw81_64
set TARGET_DIR=cmake-build-debug

echo 正在复制Qt DLL文件...
copy "%QT_DIR%\bin\Qt5Core.dll" "%TARGET_DIR%\"
copy "%QT_DIR%\bin\Qt5Gui.dll" "%TARGET_DIR%\"
copy "%QT_DIR%\bin\Qt5Widgets.dll" "%TARGET_DIR%\"
copy "%QT_DIR%\bin\Qt5Charts.dll" "%TARGET_DIR%\"
copy "%QT_DIR%\bin\Qt5Svg.dll" "%TARGET_DIR%\"
copy "%QT_DIR%\bin\Qt5Xml.dll" "%TARGET_DIR%\"

echo 正在创建插件目录...
if not exist "%TARGET_DIR%\plugins\platforms" mkdir "%TARGET_DIR%\plugins\platforms"
copy "%QT_DIR%\plugins\platforms\qwindows.dll" "%TARGET_DIR%\plugins\platforms\"

echo 完成！
