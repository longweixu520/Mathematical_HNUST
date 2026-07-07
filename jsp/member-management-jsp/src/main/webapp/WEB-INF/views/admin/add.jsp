<%@ page contentType="text/html;charset=UTF-8" language="java" %>
<!DOCTYPE html>
<html>
<head>
    <title>娣诲姞浼氬憳</title>
    <link rel="stylesheet" href="${pageContext.request.contextPath}/assets/style.css"/>
</head>
<body>
<div class="card" style="max-width:760px;">
    <h2 class="title">娣诲姞浼氬憳</h2>
    <form action="${pageContext.request.contextPath}/admin/member" method="post">
        <input type="hidden" name="action" value="add"/>
        <div class="row">
            <div class="field"><label>鐢ㄦ埛鍚?/label><input type="text" name="username" required/></div>
            <div class="field"><label>瀵嗙爜</label><input type="text" name="password" required/></div>
        </div>
        <div class="row">
            <div class="field"><label>閭</label><input type="email" name="email" required/></div>
            <div class="field"><label>鐢佃瘽</label><input type="text" name="telephone" maxlength="11" minlength="11" pattern="\\d{11}" title="请输入11位数字手机号" required/></div>
        </div>
        <button class="btn" type="submit">淇濆瓨</button>
        <a class="btn btn-light" href="${pageContext.request.contextPath}/admin/member?action=list">杩斿洖</a>
    </form>
    <div class="footer">鐗堟潈淇℃伅锛氫俊璁鐝?| 瀛﹀彿锛?023xxxxxx | 濮撳悕锛氫綘鐨勫鍚?/div>
</div>
</body>
</html>

