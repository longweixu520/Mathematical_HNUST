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

@WebServlet("/member")
public class MemberServlet extends HttpServlet {
    private final MemberService memberService = new MemberServiceImpl();

    @Override
    protected void doGet(HttpServletRequest req, HttpServletResponse resp) throws ServletException, IOException {
        HttpSession session = req.getSession(false);
        if (session == null || session.getAttribute("loginUser") == null) {
            resp.sendRedirect(req.getContextPath() + "/auth");
            return;
        }
        req.getRequestDispatcher("/WEB-INF/views/member/profile.jsp").forward(req, resp);
    }

    @Override
    protected void doPost(HttpServletRequest req, HttpServletResponse resp) throws IOException, ServletException {
        req.setCharacterEncoding("UTF-8");
        HttpSession session = req.getSession(false);
        if (session == null || session.getAttribute("loginUser") == null) {
            resp.sendRedirect(req.getContextPath() + "/auth");
            return;
        }
        Member loginUser = (Member) session.getAttribute("loginUser");
        String telephone = req.getParameter("telephone");
        if (telephone == null || !telephone.matches("^\\d{11}$")) {
            req.setAttribute("msg", "电话必须是11位数字");
            req.getRequestDispatcher("/WEB-INF/views/member/profile.jsp").forward(req, resp);
            return;
        }
        Member member = new Member();
        member.setId(loginUser.getId());
        member.setUsername(req.getParameter("username"));
        member.setPassword(req.getParameter("password"));
        member.setEmail(req.getParameter("email"));
        member.setTelephone(telephone);

        boolean ok = memberService.update(member);
        if (ok) {
            session.setAttribute("loginUser", memberService.findById(loginUser.getId()));
            req.setAttribute("msg", "修改成功");
        } else {
            req.setAttribute("msg", "修改失败");
        }
        req.getRequestDispatcher("/WEB-INF/views/member/profile.jsp").forward(req, resp);
    }
}
