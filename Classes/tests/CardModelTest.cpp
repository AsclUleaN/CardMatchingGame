/**
 * CardModelTest.cpp
 * 
 * 简单的测试文件用于验证 CardModel 的功能
 * 这不是一个完整的单元测试框架，而是一个基本的验证程序
 * 
 * 编译命令示例（需要根据您的 Cocos2d-x 环境调整）：
 * g++ -std=c++11 CardModelTest.cpp ../models/CardModel.cpp -I/path/to/cocos2d-x/cocos -o test
 */

#include "../models/CardModel.h"
#include <iostream>
#include <cassert>

// 简单的测试辅助函数
void assertTrue(bool condition, const std::string& message) {
    if (condition) {
        std::cout << "[PASS] " << message << std::endl;
    } else {
        std::cout << "[FAIL] " << message << std::endl;
    }
}

void assertFalse(bool condition, const std::string& message) {
    assertTrue(!condition, message);
}

void testConstructorAndGetters() {
    std::cout << "\n=== 测试构造函数和属性访问 ===" << std::endl;
    
    CardModel card(Suit::HEARTS, Rank::ACE);
    
    assertTrue(card.getSuit() == Suit::HEARTS, "卡牌花色应该是红桃");
    assertTrue(card.getRank() == Rank::ACE, "卡牌点数应该是 A");
    assertTrue(!card.getId().empty(), "卡牌 ID 不应该为空");
}

void testUniqueIds() {
    std::cout << "\n=== 测试唯一 ID 生成 ===" << std::endl;
    
    CardModel card1(Suit::HEARTS, Rank::ACE);
    CardModel card2(Suit::HEARTS, Rank::ACE);
    
    assertFalse(card1.getId() == card2.getId(), "两张相同的牌应该有不同的 ID");
}

void testMatchingRules() {
    std::cout << "\n=== 测试匹配规则（点数差为 1）===" << std::endl;
    
    // 测试点数差为 1 的匹配
    CardModel card1(Suit::HEARTS, Rank::FIVE);
    CardModel card2(Suit::DIAMONDS, Rank::SIX);
    assertTrue(card1.canMatchWith(card2), "点数 5 和 6 应该能匹配");
    
    // 测试反向匹配
    CardModel card3(Suit::HEARTS, Rank::SEVEN);
    CardModel card4(Suit::CLUBS, Rank::SIX);
    assertTrue(card3.canMatchWith(card4), "点数 7 和 6 应该能匹配");
    
    // 测试点数相同不匹配
    CardModel card5(Suit::HEARTS, Rank::FIVE);
    CardModel card6(Suit::DIAMONDS, Rank::FIVE);
    assertFalse(card5.canMatchWith(card6), "点数相同的牌不应该匹配");
    
    // 测试点数差为 2 不匹配
    CardModel card7(Suit::HEARTS, Rank::FIVE);
    CardModel card8(Suit::DIAMONDS, Rank::SEVEN);
    assertFalse(card7.canMatchWith(card8), "点数差为 2 的牌不应该匹配");
}

void testBoundaryCases() {
    std::cout << "\n=== 测试边界情况 ===" << std::endl;
    
    // 测试 A-2 匹配（最小边界）
    CardModel ace(Suit::HEARTS, Rank::ACE);
    CardModel two(Suit::DIAMONDS, Rank::TWO);
    assertTrue(ace.canMatchWith(two), "A 和 2 应该能匹配");
    assertTrue(two.canMatchWith(ace), "2 和 A 应该能匹配（对称性）");
    
    // 测试 K-Q 匹配（最大边界）
    CardModel king(Suit::HEARTS, Rank::KING);
    CardModel queen(Suit::DIAMONDS, Rank::QUEEN);
    assertTrue(king.canMatchWith(queen), "K 和 Q 应该能匹配");
    assertTrue(queen.canMatchWith(king), "Q 和 K 应该能匹配（对称性）");
    
    // 测试 A-K 不匹配（跨边界）
    assertFalse(ace.canMatchWith(king), "A 和 K 不应该匹配");
    assertFalse(king.canMatchWith(ace), "K 和 A 不应该匹配");
}

void testSuitIndependence() {
    std::cout << "\n=== 测试花色无关性 ===" << std::endl;
    
    // 测试相同花色能匹配
    CardModel card1(Suit::HEARTS, Rank::FIVE);
    CardModel card2(Suit::HEARTS, Rank::SIX);
    assertTrue(card1.canMatchWith(card2), "相同花色的牌应该能匹配（如果点数差为 1）");
    
    // 测试不同花色能匹配
    CardModel card3(Suit::HEARTS, Rank::FIVE);
    CardModel card4(Suit::DIAMONDS, Rank::SIX);
    assertTrue(card3.canMatchWith(card4), "不同花色的牌应该能匹配（如果点数差为 1）");
    
    // 测试所有花色组合
    Suit suits[] = {Suit::HEARTS, Suit::DIAMONDS, Suit::CLUBS, Suit::SPADES};
    bool allPassed = true;
    
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            CardModel c1(suits[i], Rank::FIVE);
            CardModel c2(suits[j], Rank::SIX);
            if (!c1.canMatchWith(c2)) {
                allPassed = false;
                break;
            }
        }
    }
    
    assertTrue(allPassed, "所有花色组合都应该遵循相同的匹配规则");
}

void testEquals() {
    std::cout << "\n=== 测试 equals 方法 ===" << std::endl;
    
    CardModel card1(Suit::HEARTS, Rank::ACE);
    CardModel card2(Suit::HEARTS, Rank::ACE);
    
    assertFalse(card1.equals(card2), "不同 ID 的卡牌应该不相等");
}

void testClone() {
    std::cout << "\n=== 测试 clone 方法 ===" << std::endl;
    
    CardModel original(Suit::HEARTS, Rank::ACE);
    CardModel cloned = original.clone();
    
    assertTrue(cloned.getSuit() == original.getSuit(), "克隆的卡牌应该有相同的花色");
    assertTrue(cloned.getRank() == original.getRank(), "克隆的卡牌应该有相同的点数");
    assertTrue(cloned.getId() == original.getId(), "克隆的卡牌应该有相同的 ID");
    assertTrue(original.equals(cloned), "克隆的卡牌应该与原卡牌相等");
}

void testMatchingSymmetry() {
    std::cout << "\n=== 测试匹配规则对称性 ===" << std::endl;
    
    CardModel card1(Suit::HEARTS, Rank::FIVE);
    CardModel card2(Suit::DIAMONDS, Rank::SIX);
    
    bool forward = card1.canMatchWith(card2);
    bool backward = card2.canMatchWith(card1);
    
    assertTrue(forward == backward, "匹配判断应该是对称的");
}

void testHelperFunctions() {
    std::cout << "\n=== 测试辅助函数 ===" << std::endl;
    
    assertTrue(CardModel::suitToString(Suit::HEARTS) == "hearts", "花色转字符串：红桃");
    assertTrue(CardModel::suitToString(Suit::DIAMONDS) == "diamonds", "花色转字符串：方片");
    assertTrue(CardModel::suitToString(Suit::CLUBS) == "clubs", "花色转字符串：梅花");
    assertTrue(CardModel::suitToString(Suit::SPADES) == "spades", "花色转字符串：黑桃");
    
    assertTrue(CardModel::rankToString(Rank::ACE) == "A", "点数转字符串：A");
    assertTrue(CardModel::rankToString(Rank::KING) == "K", "点数转字符串：K");
    assertTrue(CardModel::rankToString(Rank::QUEEN) == "Q", "点数转字符串：Q");
    assertTrue(CardModel::rankToString(Rank::JACK) == "J", "点数转字符串：J");
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "   CardModel 功能测试" << std::endl;
    std::cout << "========================================" << std::endl;
    
    testConstructorAndGetters();
    testUniqueIds();
    testMatchingRules();
    testBoundaryCases();
    testSuitIndependence();
    testEquals();
    testClone();
    testMatchingSymmetry();
    testHelperFunctions();
    
    std::cout << "\n========================================" << std::endl;
    std::cout << "   测试完成" << std::endl;
    std::cout << "========================================" << std::endl;
    
    return 0;
}
