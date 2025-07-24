# python

## 安装pip
1. 下载安装脚本: `curl https://bootstrap.pypa.io/get-pip.py -o get-pip.py`
2. 运行安装脚本: 
   - 或`python get-pip.py`，可能会超时
   - 或使用国内境像：`python get-pip.py -i https://pypi.tuna.tsinghua.edu.cn/simple`

## 如何将python脚本生成exe文件
1. 安装`PyInstaller`: 
   - 或`pip install pyinstaller` 
   - 或`python -m pip install pyinstaller`
   - 或使用国内境像：`python -m pip install -i https://pypi.tuna.tsinghua.edu.cn/simple pyinstaller`
   - 注意：`python2.7`安装`pyinstaller`
      - `python -m pip install -i https://pypi.tuna.tsinghua.edu.cn/simple pyinstaller==3.4`
2. 打包：
   - 或`/c/Python312/Scripts/pyinstaller.exe --onefile cpplint.py`
   - 或`/c/Python27/Scripts/pyinstaller.exe --onefile cpplint.py`
      - 注意：cpplint脚本只能用python 2.7
