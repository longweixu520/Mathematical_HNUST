<%@ page contentType="text/html;charset=UTF-8" language="java" %>
<!DOCTYPE html>
<html>
<head>
    <title>会员登录</title>
    <link rel="stylesheet" href="${pageContext.request.contextPath}/assets/style.css"/>
</head>
<body>
<div class="card" style="max-width:560px;">
    <h2 class="title">会员管理系统</h2>
    <p class="subtitle">请选择登录角色，非会员请先注册</p>

    <p class="msg-err">${msg}</p>

    <form action="${pageContext.request.contextPath}/auth" method="post">
        <input type="hidden" name="action" value="login"/>
        <div class="row">
            <div class="field">
                <label>用户名</label>
                <input type="text" name="username" required/>
            </div>
        </div>
        <div class="row">
            <div class="field">
                <label>密码</label>
                <input type="password" name="password" required/>
            </div>
        </div>
        <div class="row">
            <div class="field">
                <label>登录身份</label>
                <select name="role" required>
                    <option value="member">普通会员</option>
                    <option value="admin">管理员</option>
                </select>
            </div>
        </div>
        <div class="btn-center">
            <button class="btn" type="submit">登录系统</button>
        </div>
    </form>

    <p class="links" style="margin-top:14px;">
        <a href="${pageContext.request.contextPath}/auth?action=toRegister">非会员去注册</a>
    </p>

    <div style="margin-top:12px;padding:12px;border:1px solid #cfe0fb;border-radius:10px;background:#f7fbff;color:#37567a;line-height:1.8;">
        <strong>账号说明：</strong><br/>
        1. 管理员账号（系统预置）：<code>admin / 123456</code><br/>
        2. 普通会员账号：使用注册页自行注册后登录<br/>
        3. 登录时请把“登录身份”与账号类型对应选择
    </div>

    <div class="footer">版权信息：信计X班 | 学号：2023xxxxxx | 姓名：你的姓名</div>
</div>
</body>
</html>
