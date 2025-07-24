# git 知识

## hooks
- `pre-commit`

## 项目配置
- 配置本仓库用户名和邮箱
   - `git config user.name liang.xu`
   - `git config user.email whitebrow_dev@163.com`
- 创建新仓库
   - `git clone git@<git域名>/x_plat.git`
   - `cd x_plat`
   - `git switch -c main`
   - `git push -u origin main`

## 命令
- 查看所有tag`git tag --list`
- 从当前commit创建tag`git tag <new_tag_name>`
- 从tag创建分支`git branch <new-branch-name> <tag-name>`
- 删除正则匹配的分支`git branch | grep "pattern" | xargs git branch -D`
- 清除远端匹配的TAG
   - 显示所有TAG：
      - `git ls-remote --tags origin |  grep 'refs/tags/feature-1.0.0.*[0-9]$' | awk '{print $2}'`
   - 清除远端匹配的TAG，但是保留其中某个TAG
      - `git ls-remote --tags origin |  grep 'refs/tags/feature-1.0.0.*[0-9]$' | grep -v -e 'refs/tags/release-1.0.0.100' | awk '{print $2}' | xargs -I {} git push origin :{}`
- 清除旧的remote分支`git remote prune origin`

## 备注
- 配置提交代码的用户名和邮箱
   ```bash
   # 配置全局的
   git config --global user.name "My Name"
   git config --global user.email "my-name@chromium.org"
   git config --global core.autocrlf false
   git config --global core.filemode false
   git config --global branch.autosetuprebase always
   # 配置单个仓库的
   git config user.name "liang.xu"
   git config user.email "whitebrow_dev@163.com"
   ```
