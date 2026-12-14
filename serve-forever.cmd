@echo off
@REM 切换到当前 bat 文件所在目录
cd /d "%~dp0"

@REM  REM 初始化 conda（根据你的安装路径修改下面这行的路径）
@REM  call "C:\Users\%USERNAME%\miniconda3\Scripts\activate.bat"

@REM  REM 激活指定环境（把 myenv 换成你的环境名）
@REM  call conda activate gyhtyzx

@REM 运行 python 脚本（把 script.py 换成你的脚本名）
@REM python ./python/main.py

c://Users/liste/miniconda3/envs/gyhtyzx/python ./python/main.py
@REM  python ./python/main.py

pause