:: Turns off command echoing.
@echo off
:: Sets the QT_DIR variable to the Qt installation path.
set QT_DIR=D:/QT/5.15.0/mingw81_64
:: Sets the TARGET_DIR variable to the build output directory.
set TARGET_DIR=cmake-build-debug

:: Displays a message indicating that Qt DLL files are being copied.
echo 正在复制Qt DLL文件...
:: Copies the Qt5Core.dll to the target directory.
copy "%QT_DIR%\bin\Qt5Core.dll" "%TARGET_DIR%\"
:: Copies the Qt5Gui.dll to the target directory.
copy "%QT_DIR%\bin\Qt5Gui.dll" "%TARGET_DIR%\"
:: Copies the Qt5Widgets.dll to the target directory.
copy "%QT_DIR%\bin\Qt5Widgets.dll" "%TARGET_DIR%\"
:: Copies the Qt5Charts.dll to the target directory.
copy "%QT_DIR%\bin\Qt5Charts.dll" "%TARGET_DIR%\"
:: Copies the Qt5Svg.dll to the target directory.
copy "%QT_DIR%\bin\Qt5Svg.dll" "%TARGET_DIR%\"
:: Copies the Qt5Xml.dll to the target directory.
copy "%QT_DIR%\bin\Qt5Xml.dll" "%TARGET_DIR%\"

:: Displays a message indicating that plugin directories are being created.
echo 正在创建插件目录...
:: Checks if the plugins\platforms directory exists in the target directory, and creates it if not.
if not exist "%TARGET_DIR%\plugins\platforms" mkdir "%TARGET_DIR%\plugins\platforms"
:: Copies the qwindows.dll platform plugin to the target directory.
copy "%QT_DIR%\plugins\platforms\qwindows.dll" "%TARGET_DIR%\plugins\platforms\"

:: Displays a completion message.
echo 完成！
