<%@ page contentType="text/html;charset=UTF-8" language="java" %>
<%@ taglib prefix="c" uri="http://java.sun.com/jsp/jstl/core" %>
<!DOCTYPE html>
<html>
<head>
    <title>管理员-会员管理</title>
    <link rel="stylesheet" href="${pageContext.request.contextPath}/assets/style.css"/>
</head>
<body>
<div class="card">
    <h2 class="title">管理员后台</h2>
    <p class="subtitle">管理员也是会员，可查询全部会员信息并执行增删改查</p>

    <p class="msg-ok">
        <c:out value="${sessionScope.flashMsg}"/>
        <c:remove var="flashMsg" scope="session"/>
    </p>
    <p class="msg-err">${queryMsg}</p>

    <div class="row">
        <div class="field">
            <form action="${pageContext.request.contextPath}/admin/member" method="get">
                <input type="hidden" name="action" value="queryById"/>
                <label>按会员号查询</label>
                <div class="row" style="margin-bottom:0;">
                    <input type="text" name="queryId" placeholder="输入会员号"/>
                    <button class="btn" type="submit">查询</button>
                </div>
            </form>
        </div>
        <div class="field">
            <form action="${pageContext.request.contextPath}/admin/member" method="get">
                <input type="hidden" name="action" value="queryByNamePwd"/>
                <label>按会员名和密码查询（支持模糊）</label>
                <div class="row" style="margin-bottom:0;">
                    <input type="text" name="queryUsername" placeholder="会员名"/>
                    <input type="text" name="queryPassword" placeholder="密码"/>
                    <button class="btn" type="submit">查询</button>
                </div>
            </form>
        </div>
    </div>

    <div class="links" style="margin:10px 0 16px;">
        <a href="${pageContext.request.contextPath}/admin/member?action=list">查询所有会员</a>
        <a href="${pageContext.request.contextPath}/admin/member?action=toAdd">添加会员</a>
        <a href="${pageContext.request.contextPath}/logout">退出登录</a>
    </div>

    <div class="table-wrap">
        <table>
            <tr>
                <th>ID</th><th>用户名</th><th>密码</th><th>邮箱</th><th>电话</th><th>操作</th>
            </tr>
            <c:forEach items="${members}" var="m">
                <tr>
                    <td>${m.id}</td>
                    <td>${m.username}</td>
                    <td>${m.password}</td>
                    <td>${m.email}</td>
                    <td>${m.telephone}</td>
                    <td>
                        <a href="${pageContext.request.contextPath}/admin/member?action=toEdit&id=${m.id}">修改</a>
                        <form class="inline-form" action="${pageContext.request.contextPath}/admin/member" method="post">
                            <input type="hidden" name="action" value="delete"/>
                            <input type="hidden" name="id" value="${m.id}"/>
                            <button class="btn btn-light" type="submit" onclick="return confirm('确定删除该会员吗？');">删除</button>
                        </form>
                    </td>
                </tr>
            </c:forEach>
        </table>
    </div>

    <div class="footer">版权信息：信计X班 | 学号：2023xxxxxx | 姓名：你的姓名</div>
</div>
</body>
</html>
