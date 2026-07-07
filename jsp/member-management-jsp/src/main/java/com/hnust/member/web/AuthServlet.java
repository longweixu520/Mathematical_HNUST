package com.hnust.member.web;

import com.hnust.member.model.Member;
import com.hnust.member.service.MemberService;
import com.hnust.member.service.impl.MemberServiceImpl;

import javax.servlet.ServletException;
import javax.servlet.annotation.WebServlet;
import javax.servlet.http.HttpServlet;
import javax.servlet.http.HttpServletRequest;
import javax.servlet.http.HttpServletResponse;
import javax.servlet.http.HttpSession;
import java.io.IOException;

@WebServlet("/auth")
public class AuthServlet extends HttpServlet {
    private final MemberService memberService = new MemberServiceImpl();

    @Override
    protected void doGet(HttpServletRequest req, HttpServletResponse resp) throws ServletException, IOException {
        String action = req.getParameter("action");
        if ("toRegister".equals(action)) {
            req.getRequestDispatcher("/WEB-INF/views/register.jsp").forward(req, resp);
            return;
        }
        req.getRequestDispatcher("/WEB-INF/views/login.jsp").forward(req, resp);
    }

    @Override
    protected void doPost(HttpServletRequest req, HttpServletResponse resp) throws IOException, ServletException {
        req.setCharacterEncoding("UTF-8");
        String action = req.getParameter("action");

        if ("register".equals(action)) {
            String telephone = req.getParameter("telephone");
            if (!isValidTelephone(telephone)) {
                req.setAttribute("msg", "电话必须是11位数字");
                req.getRequestDispatcher("/WEB-INF/views/register.jsp").forward(req, resp);
                return;
            }
            Member member = new Member();
            member.setUsername(req.getParameter("username"));
            member.setPassword(req.getParameter("password"));
            member.setEmail(req.getParameter("email"));
            member.setTelephone(telephone);
            boolean ok = memberService.register(member);
            if (ok) {
                req.setAttribute("msg", "注册成功，请登录");
                req.getRequestDispatcher("/WEB-INF/views/login.jsp").forward(req, resp);
            } else {
                req.setAttribute("msg", "该会员已存在，请重新注册");
                req.getRequestDispatcher("/WEB-INF/views/register.jsp").forward(req, resp);
            }
            return;
        }

        if ("login".equals(action)) {
            String username = req.getParameter("username");
            String password = req.getParameter("password");
            String role = req.getParameter("role");
            Member member = memberService.login(username, password);

            if (member == null) {
                req.setAttribute("msg", "用户名或密码错误");
                req.getRequestDispatcher("/WEB-INF/views/login.jsp").forward(req, resp);
                return;
            }

            boolean adminAccount = "admin".equals(member.getUsername());
            if ("admin".equals(role) && !adminAccount) {
                req.setAttribute("msg", "当前账号不是管理员，请选择普通会员登录");
                req.getRequestDispatcher("/WEB-INF/views/login.jsp").forward(req, resp);
                return;
            }
            if ("member".equals(role) && adminAccount) {
                req.setAttribute("msg", "管理员账号请使用管理员登录");
                req.getRequestDispatcher("/WEB-INF/views/login.jsp").forward(req, resp);
                return;
            }

            HttpSession session = req.getSession();
            session.setAttribute("loginUser", member);
            session.setAttribute("role", adminAccount ? "admin" : "member");

            if (adminAccount) {
                resp.sendRedirect(req.getContextPath() + "/admin/member?action=list");
            } else {
                resp.sendRedirect(req.getContextPath() + "/member?action=profile");
            }
            return;
        }

        resp.sendRedirect(req.getContextPath() + "/auth");
    }

    private boolean isValidTelephone(String telephone) {
        return telephone != null && telephone.matches("^\\d{11}$");
    }
}
