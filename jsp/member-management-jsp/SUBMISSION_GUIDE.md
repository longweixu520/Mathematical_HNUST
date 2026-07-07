# JSP课程设计提交说明（IDEA版）

## 1. 项目导入与运行
1. IDEA 打开目录：`D:\Zoeln\study\jsp\member-management-jsp`
2. 配置 Tomcat（9/10 均可，需支持 Servlet 4.0）
3. 执行 `sql/memberdb.sql` 初始化数据库
4. 修改数据库连接：`src/main/java/com/hnust/member/util/DBUtil.java` 中用户名和密码
5. 启动后访问：`http://localhost:8080/member-management-jsp/`

默认账号：
- 管理员：`admin / 123456`
- 普通会员：`zhangsan / 123456`

## 2. 对应评分点截图顺序（按老师给的表）
1. IDEA 项目结构图（可替代 Eclipse 项目结构图）
2. 数据库 `members` 表结构 + 表中测试数据 + `memberdb.sql` 代码截图
3. `pom.xml` 中 `mysql-connector-java`、`jstl` 依赖截图（可替代手工 jar 配置）
4. `DBUtil.java` 数据库连接代码截图
5. 视图层代码截图（`login.jsp`、`register.jsp`、`admin/list.jsp` 任意组合）
6. 模型层实体类截图（`Member.java`）
7. 数据访问接口与实现截图（`MemberDao.java`、`MemberDaoImpl.java`）
8. 控制层代码截图（`AuthServlet.java`、`AdminMemberServlet.java`）
9. 运行结果截图：注册/Ajax唯一性提示/登录/会员修改/管理员增删改查
10. 代码规范和测试流程截图（命名规范、分层结构、功能测试步骤）

## 3. 功能对应关系
- 注册功能：`AuthServlet` + `register.jsp` + `RegisterCheckServlet(Ajax)`
- 登录功能：`AuthServlet` + `login.jsp`
- 查询功能：`AdminMemberServlet(action=list)` + `admin/list.jsp`
- 删除功能：`AdminMemberServlet(action=delete)`
- 添加功能：`AdminMemberServlet(action=add)` + `admin/add.jsp`
- 修改功能：
  - 会员修改本人：`MemberServlet` + `member/profile.jsp`
  - 管理员修改会员：`AdminMemberServlet(action=edit)` + `admin/edit.jsp`
