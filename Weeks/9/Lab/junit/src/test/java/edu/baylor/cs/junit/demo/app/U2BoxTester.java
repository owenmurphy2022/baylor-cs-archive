package edu.baylor.cs.junit.demo.app;
import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.stream.Stream;

import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.DisplayName;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.Arguments;
import org.junit.jupiter.params.provider.MethodSource;

import edu.baylor.cs.junit.demo.app.impl.U2MusicBoxRejectingCents;
import edu.baylor.cs.junit.demo.app.objects.Coin;

public class U2BoxTester extends BoxTester {
	
    @BeforeEach
    void init() {
    	box = new U2MusicBoxRejectingCents();
    }

    /**
     * We are overriding the inherited one as we do not accept cents
     */
    @Test
    void feed() {
    	box.insertCoin(Coin.dollar);
    	assertEquals(1.0f, box.balance(), "Dollar expected");
    }
    
    /*
     * Overriding because no cents accepted
     */
    @Test
    void playFailPaid() { 
    	box.insertCoin(Coin.dollar);
    	String out = box.playSong(8);
    	assertEquals("Not enough credit", out);
    }
    
    @DisplayName("Should calculate the correct sum")
    @ParameterizedTest(name = "{index} => coins={0}, total={1}")
    @MethodSource("coins")
    void feedParams(Coin[] coins, float total) {
    	for (Coin coin : coins) {
    		box.insertCoin(coin);
		}
    	assertEquals(total, box.balance(), "Same total expected");
    }
    
    /*
     * Overriding method to test new number of coins only being dollars
     */
    @SuppressWarnings("unused")
	private static Stream<Arguments> coins() {
    	return Stream.of(
                Arguments.of(new Coin[]{Coin.dollar,Coin.dollar,Coin.dollar}, 3f),
                Arguments.of(new Coin[]{Coin.dollar}, 1f),
                Arguments.of(new Coin[]{Coin.dollar,Coin.dollar}, 2f)
        );
    }
    
    @Test
    void feedWithCentIgnores() {
    	box.insertCoin(Coin.dollar);
    	box.insertCoin(Coin.cent);
    	box.insertCoin(Coin.dime);
    	box.insertCoin(Coin.nicle);
    	box.insertCoin(Coin.quarter);
    	assertEquals(1f, box.balance(), "One Dollar expected");
    }
    
    @Test
    //@Disabled("TODO: need to fix :)... yes you!")
    @DisplayName("\"correctDeduction\" fixed by OM")
    void correctDeduction() {
    	box.insertCoin(Coin.dollar);
    	box.playSong(1);
    	assertEquals(0.0f,box.balance());
    }
    
    

}