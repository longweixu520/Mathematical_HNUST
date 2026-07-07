<%@ page contentType="text/html;charset=UTF-8" language="java" %>
<!DOCTYPE html>
<html>
<head>
    <title>会员中心</title>
    <link rel="stylesheet" href="${pageContext.request.contextPath}/assets/style.css"/>
</head>
<body>
<div class="card" style="max-width:760px;">
    <h2 class="title">普通会员中心</h2>
    <p class="subtitle">可查看并修改个人基本信息</p>
    <p class="msg-ok">${msg}</p>

    <form action="${pageContext.request.contextPath}/member" method="post">
        <div class="row">
            <div class="field"><label>会员号</label><input type="text" value="${sessionScope.loginUser.id}" readonly/></div>
            <div class="field"><label>用户名</label><input type="text" name="username" value="${sessionScope.loginUser.username}" required/></div>
        </div>
        <div class="row">
            <div class="field"><label>密码</label><input type="text" name="password" value="${sessionScope.loginUser.password}" required/></div>
            <div class="field"><label>邮箱</label><input type="email" name="email" value="${sessionScope.loginUser.email}" required/></div>
        </div>
        <div class="row">
            <div class="field"><label>电话</label><input type="text" name="telephone" value="${sessionScope.loginUser.telephone}" maxlength="11" minlength="11" pattern="\\d{11}" title="请输入11位数字手机号" required/></div>
        </div>
        <button class="btn" type="submit">保存修改</button>
        <a class="btn btn-light" href="${pageContext.request.contextPath}/logout">退出登录</a>
    </form>

    <div class="footer">版权信息：信计X班 | 学号：2023xxxxxx | 姓名：你的姓名</div>
</div>
</body>
</html>
