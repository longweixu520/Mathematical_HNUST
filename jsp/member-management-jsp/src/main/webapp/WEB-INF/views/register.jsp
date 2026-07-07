<%@ page contentType="text/html;charset=UTF-8" language="java" %>
<!DOCTYPE html>
<html>
<head>
    <title>浼氬憳娉ㄥ唽</title>
    <link rel="stylesheet" href="${pageContext.request.contextPath}/assets/style.css"/>
    <script>
        function checkUsername() {
            const username = document.getElementById("username").value;
            if (!username) return;
            const xhr = new XMLHttpRequest();
            xhr.open("GET", "${pageContext.request.contextPath}/api/check-username?username=" + encodeURIComponent(username), true);
            xhr.onreadystatechange = function () {
                if (xhr.readyState === 4 && xhr.status === 200) {
                    const tip = document.getElementById("tip");
                    if (xhr.responseText === "EXISTS") {
                        tip.innerText = "璇ヤ細鍛樺凡瀛樺湪锛岃閲嶆柊娉ㄥ唽";
                        tip.className = "msg-err";
                    } else {
                        tip.innerText = "鐢ㄦ埛鍚嶅彲鐢?;
                        tip.className = "msg-ok";
                    }
                }
            };
            xhr.send();
        }
    </script>
</head>
<body>
<div class="card" style="max-width:680px;">
    <h2 class="title">浼氬憳娉ㄥ唽</h2>
    <p class="msg-err">${msg}</p>
    <form action="${pageContext.request.contextPath}/auth" method="post">
        <input type="hidden" name="action" value="register"/>
        <div class="row">
            <div class="field">
                <label>鐢ㄦ埛鍚?/label>
                <input id="username" type="text" name="username" onblur="checkUsername()" required/>
                <div id="tip"></div>
            </div>
            <div class="field">
                <label>瀵嗙爜</label>
                <input type="password" name="password" required/>
            </div>
        </div>
        <div class="row">
            <div class="field">
                <label>閭</label>
                <input type="email" name="email" required/>
            </div>
            <div class="field">
                <label>鐢佃瘽</label>
                <input type="text" name="telephone" maxlength="11" minlength="11" pattern="\\d{11}" title="请输入11位数字手机号" required/>
            </div>
        </div>
        <button class="btn" type="submit">鎻愪氦娉ㄥ唽</button>
    </form>
    <p class="links" style="margin-top:14px;"><a href="${pageContext.request.contextPath}/auth">杩斿洖鐧诲綍</a></p>
    <div class="footer">鐗堟潈淇℃伅锛氫俊璁鐝?| 瀛﹀彿锛?023xxxxxx | 濮撳悕锛氫綘鐨勫鍚?/div>
</div>
</body>
</html>

