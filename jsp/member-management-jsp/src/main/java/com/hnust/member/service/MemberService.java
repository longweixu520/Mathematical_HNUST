package com.hnust.member.service;

import com.hnust.member.model.Member;

import java.util.List;

public interface MemberService {
    boolean register(Member member);
    Member login(String username, String password);
    boolean update(Member member);
    boolean delete(int id);
    Member findById(int id);
    boolean usernameExists(String username);
    List<Member> findAll();
    List<Member> findByUsernameAndPasswordLike(String username, String password);
}
