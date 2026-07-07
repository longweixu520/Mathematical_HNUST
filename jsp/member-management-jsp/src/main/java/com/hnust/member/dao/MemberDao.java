package com.hnust.member.dao;

import com.hnust.member.model.Member;

import java.util.List;

public interface MemberDao {
    int save(Member member);
    int update(Member member);
    int deleteById(int id);
    Member findById(int id);
    Member findByUsernameAndPassword(String username, String password);
    boolean existsByUsername(String username);
    List<Member> findAll();
    List<Member> findByUsernameAndPasswordLike(String username, String password);
}
