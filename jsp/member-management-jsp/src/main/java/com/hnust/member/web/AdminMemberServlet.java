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
import java.util.ArrayList;
import java.util.List;

@WebServlet("/admin/member")
public class AdminMemberServlet extends HttpServlet {
    private final MemberService memberService = new MemberServiceImpl();

    @Override
    protected void doGet(HttpServletRequest req, HttpServletResponse resp) throws ServletException, IOException {
        if (!isAdmin(req.getSession(false))) {
            resp.sendRedirect(req.getContextPath() + "/auth");
            return;
        }

        String action = req.getParameter("action");
        if ("toAdd".equals(action)) {
            req.getRequestDispatcher("/WEB-INF/views/admin/add.jsp").forward(req, resp);
            return;
        }
        if ("toEdit".equals(action)) {
            int id = Integer.parseInt(req.getParameter("id"));
            req.setAttribute("member", memberService.findById(id));
            req.getRequestDispatcher("/WEB-INF/views/admin/edit.jsp").forward(req, resp);
            return;
        }
        if ("queryById".equals(action)) {
            queryById(req);
            req.getRequestDispatcher("/WEB-INF/views/admin/list.jsp").forward(req, resp);
            return;
        }
        if ("queryByNamePwd".equals(action)) {
            queryByNamePwd(req);
            req.getRequestDispatcher("/WEB-INF/views/admin/list.jsp").forward(req, resp);
            return;
        }

        req.setAttribute("members", memberService.findAll());
        req.getRequestDispatcher("/WEB-INF/views/admin/list.jsp").forward(req, resp);
    }

    @Override
    protected void doPost(HttpServletRequest req, HttpServletResponse resp) throws IOException, ServletException {
        req.setCharacterEncoding("UTF-8");
        if (!isAdmin(req.getSession(false))) {
            resp.sendRedirect(req.getContextPath() + "/auth");
            return;
        }

        String action = req.getParameter("action");
        if ("add".equals(action)) {
            if (!isValidTelephone(req.getParameter("telephone"))) {
                req.getSession().setAttribute("flashMsg", "电话必须是11位数字");
                resp.sendRedirect(req.getContextPath() + "/admin/member?action=toAdd");
                return;
            }
            Member m = extractMember(req);
            boolean ok = memberService.register(m);
            req.getSession().setAttribute("flashMsg", ok ? "添加成功" : "添加失败，用户名已存在");
            resp.sendRedirect(req.getContextPath() + "/admin/member?action=list");
            return;
        }
        if ("edit".equals(action)) {
            if (!isValidTelephone(req.getParameter("telephone"))) {
                req.getSession().setAttribute("flashMsg", "电话必须是11位数字");
                resp.sendRedirect(req.getContextPath() + "/admin/member?action=toEdit&id=" + req.getParameter("id"));
                return;
            }
            Member m = extractMember(req);
            m.setId(Integer.parseInt(req.getParameter("id")));
            boolean ok = memberService.update(m);
            req.getSession().setAttribute("flashMsg", ok ? "修改成功" : "修改失败");
            resp.sendRedirect(req.getContextPath() + "/admin/member?action=list");
            return;
        }
        if ("delete".equals(action)) {
            int id = Integer.parseInt(req.getParameter("id"));
            boolean ok = memberService.delete(id);
            req.getSession().setAttribute("flashMsg", ok ? "删除成功" : "删除失败");
            resp.sendRedirect(req.getContextPath() + "/admin/member?action=list");
            return;
        }
        resp.sendRedirect(req.getContextPath() + "/admin/member?action=list");
    }

    private void queryById(HttpServletRequest req) {
        String idText = req.getParameter("queryId");
        List<Member> members = new ArrayList<>();
        if (idText != null && !idText.trim().isEmpty()) {
            try {
                int id = Integer.parseInt(idText.trim());
                Member m = memberService.findById(id);
                if (m != null) {
                    members.add(m);
                }
            } catch (NumberFormatException ignored) {
                req.setAttribute("queryMsg", "会员号必须是数字");
            }
        }
        req.setAttribute("members", members);
    }

    private void queryByNamePwd(HttpServletRequest req) {
        String username = req.getParameter("queryUsername");
        String password = req.getParameter("queryPassword");
        req.setAttribute("members", memberService.findByUsernameAndPasswordLike(username, password));
    }

    private Member extractMember(HttpServletRequest req) {
        Member m = new Member();
        m.setUsername(req.getParameter("username"));
        m.setPassword(req.getParameter("password"));
        m.setEmail(req.getParameter("email"));
        m.setTelephone(req.getParameter("telephone"));
        return m;
    }

    private boolean isAdmin(HttpSession session) {
        if (session == null) {
            return false;
        }
        Object obj = session.getAttribute("loginUser");
        if (!(obj instanceof Member)) {
            return false;
        }
        return "admin".equals(((Member) obj).getUsername());
    }

    private boolean isValidTelephone(String telephone) {
        return telephone != null && telephone.matches("^\\d{11}$");
    }
}
