package com.hnust.member.web;

import com.hnust.member.service.MemberService;
import com.hnust.member.service.impl.MemberServiceImpl;

import javax.servlet.ServletException;
import javax.servlet.annotation.WebServlet;
import javax.servlet.http.HttpServlet;
import javax.servlet.http.HttpServletRequest;
import javax.servlet.http.HttpServletResponse;
import java.io.IOException;

@WebServlet("/api/check-username")
public class RegisterCheckServlet extends HttpServlet {
    private final MemberService memberService = new MemberServiceImpl();

    @Override
    protected void doGet(HttpServletRequest req, HttpServletResponse resp) throws ServletException, IOException {
        String username = req.getParameter("username");
        boolean exists = memberService.usernameExists(username);
        resp.setContentType("text/plain;charset=UTF-8");
        if (exists) {
            resp.getWriter().write("EXISTS");
        } else {
            resp.getWriter().write("OK");
        }
    }
}
