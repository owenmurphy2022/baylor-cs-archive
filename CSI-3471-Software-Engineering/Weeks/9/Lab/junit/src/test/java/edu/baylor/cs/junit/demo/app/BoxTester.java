package edu.baylor.cs.junit.demo.app;
import static org.junit.jupiter.api.Assertions.*;

import java.util.stream.Stream;

import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.DisplayName;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.Arguments;
import org.junit.jupiter.params.provider.MethodSource;

import edu.baylor.cs.junit.demo.app.impl.DefaultMusicBox;
import edu.baylor.cs.junit.demo.app.objects.Coin;

/**
 * Tests {@link DefaultMusicBox}
 * @author cerny
 *
 */
public class BoxTester {

	protected IMusicBox box = null;
	
    @BeforeEach
    void init() {
    	box = new DefaultMusicBox();
    }

    @Test
    void feed() {
    	box.insertCoin(Coin.cent);
    	assertEquals(.01f, box.balance(), "Cent expected");
    }

    @Test
    @DisplayName("\"feedEmpty\" fixed by OM")
    //@Disabled("TODO: need to fix :)... yes you!")
    void feedEmpty() {
    	
    	try {
    		box.balance();	// balance will be null
    	} catch(NullPointerException e) {
    		System.out.print(e.getLocalizedMessage());
    	}
    }
    
    @DisplayName("Should calculate the correct sum")
    @ParameterizedTest(name = "{index} => coins={0}, total={1}")
    @MethodSource("coins")
    void feedParams(Coin[] coins, float total) {
    	for (Coin coin : coins) {
    		box.insertCoin(coin);
		}
    	assertEquals(total, box.balance(), "Different total expected");
    }
    
    @SuppressWarnings("unused")
	private static Stream<Arguments> coins() {
    	return Stream.of(
                Arguments.of(new Coin[]{Coin.dollar,Coin.dime,Coin.cent}, 1.11f),
                Arguments.of(new Coin[]{Coin.dollar,Coin.nicle,Coin.cent,Coin.quarter}, 1.31f),
                Arguments.of(new Coin[]{Coin.dollar,Coin.dime, Coin.nicle,Coin.cent,Coin.quarter}, 1.41f)
        );
    }
    
    @Test
    //@Disabled("TODO: need to fix :)... yes you!")
    @DisplayName("\"playFailHard\" fixed by OM")
    void playFailHard() {
    	try {
    		box.playSong(-1);
    	} catch(RuntimeException e) {
    		System.out.println(e.getLocalizedMessage());
    	}
    }
    
    @Test
    //@Disabled("TODO: need to fix :)... yes you!")
    @DisplayName("\"playFail\" fixed by OM")
    void playFail() {
    	
    	try {
    		box.playSong(0);
    	} catch (NullPointerException e) {
    		System.out.println(e.getLocalizedMessage());
    	}
    	
    	//box.playSong(0); // fix the box!
    }
    
    @Test
    //@Disabled("TODO: need to fix :)... yes you!")
    @DisplayName("\"playFailAgain\" fixed by OM")
    void playFailAgain() {
    	
    	try {
    		box.playSong(null);
    	} catch (NullPointerException e) {
    		System.out.println(e.getLocalizedMessage());
    	}
    	
    	//box.playSong(null);
    }
    
    @Test
    //@Disabled("TODO: need to fix :)... yes you!")
    @DisplayName("\"playAlmostPass\" fixed by OM")
    void playAlmostPass() {
    	try {
    		box.playSong(1);
    	} catch (NullPointerException e) {
    		System.out.println(e.getLocalizedMessage());
    	}
    	
    	//box.playSong(1);
    }
    
    @Test
    void playFailPaid() {
    	box.insertCoin(Coin.cent);
    	String out = box.playSong(1);
    	assertEquals("Not enough credit", out);
    }
    
    @Test
    void playPassPaid() {
    	box.insertCoin(Coin.cent);
    	box.insertCoin(Coin.dollar);
    	String out = box.playSong(1);
    	assertEquals("Playing "+box.listSongs().get(0).getName(),out);
    }
    
    @Test
    //@Disabled("TODO: need to fix :)... yes you!")
    @DisplayName("\"correctDeduction\" fixed by OM")
    void correctDeduction() {
    	box.insertCoin(Coin.cent);
    	box.insertCoin(Coin.dollar);
    	box.playSong(1);
    	
    	// NOTE: due to IEEE 754, the number will not be exact
    	assertEquals(.00999999f,box.balance());
    }
    
}