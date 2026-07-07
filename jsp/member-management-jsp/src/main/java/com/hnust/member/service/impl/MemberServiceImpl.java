package com.hnust.member.service.impl;

import com.hnust.member.dao.MemberDao;
import com.hnust.member.dao.impl.MemberDaoImpl;
import com.hnust.member.model.Member;
import com.hnust.member.service.MemberService;

import java.util.List;

public class MemberServiceImpl implements MemberService {
    private final MemberDao memberDao = new MemberDaoImpl();

    @Override
    public boolean register(Member member) {
        if (memberDao.existsByUsername(member.getUsername())) {
            return false;
        }
        return memberDao.save(member) > 0;
    }

    @Override
    public Member login(String username, String password) {
        return memberDao.findByUsernameAndPassword(username, password);
    }

    @Override
    public boolean update(Member member) {
        return memberDao.update(member) > 0;
    }

    @Override
    public boolean delete(int id) {
        return memberDao.deleteById(id) > 0;
    }

    @Override
    public Member findById(int id) {
        return memberDao.findById(id);
    }

    @Override
    public boolean usernameExists(String username) {
        return memberDao.existsByUsername(username);
    }

    @Override
    public List<Member> findAll() {
        return memberDao.findAll();
    }

    @Override
    public List<Member> findByUsernameAndPasswordLike(String username, String password) {
        return memberDao.findByUsernameAndPasswordLike(username, password);
    }
}
