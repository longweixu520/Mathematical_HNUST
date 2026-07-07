<%@ page contentType="text/html;charset=UTF-8" language="java" %>
<!DOCTYPE html>
<html>
<head>
    <title>淇敼浼氬憳</title>
    <link rel="stylesheet" href="${pageContext.request.contextPath}/assets/style.css"/>
</head>
<body>
<div class="card" style="max-width:760px;">
    <h2 class="title">淇敼浼氬憳</h2>
    <form action="${pageContext.request.contextPath}/admin/member" method="post">
        <input type="hidden" name="action" value="edit"/>
        <input type="hidden" name="id" value="${member.id}"/>
        <div class="row">
            <div class="field"><label>浼氬憳鍙?/label><input type="text" value="${member.id}" readonly/></div>
            <div class="field"><label>鐢ㄦ埛鍚?/label><input type="text" name="username" value="${member.username}" required/></div>
        </div>
        <div class="row">
            <div class="field"><label>瀵嗙爜</label><input type="text" name="password" value="${member.password}" required/></div>
            <div class="field"><label>閭</label><input type="email" name="email" value="${member.email}" required/></div>
        </div>
        <div class="row">
            <div class="field"><label>鐢佃瘽</label><input type="text" name="telephone" value="${member.telephone}" maxlength="11" minlength="11" pattern="\\d{11}" title="请输入11位数字手机号" required/></div>
        </div>
        <button class="btn" type="submit">淇濆瓨淇敼</button>
        <a class="btn btn-light" href="${pageContext.request.contextPath}/admin/member?action=list">杩斿洖</a>
    </form>
    <div class="footer">鐗堟潈淇℃伅锛氫俊璁鐝?| 瀛﹀彿锛?023xxxxxx | 濮撳悕锛氫綘鐨勫鍚?/div>
</div>
</body>
</html>

