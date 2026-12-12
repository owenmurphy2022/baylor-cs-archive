package tester;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.fail;

import java.util.ArrayList;
import java.util.Date;

import org.junit.jupiter.api.AfterAll;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeAll;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Disabled;
import org.junit.jupiter.api.DisplayName;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvFileSource;

import bookstores.Book;
import bookstores.Bookstore;
import bookstores.DateAdapter;

public class BookstoreTest {

	Bookstore b = null;
	
	@BeforeEach
	void init() {
		b = new Bookstore();
	}
	
	@Test 
	void getBooksListSizeTest() {
		ArrayList<Book> list = new ArrayList<Book>();
		list.add(new Book());
		list.add(new Book());
		list.add(new Book());
		b.setBookList(list);
	
		assertEquals(3, b.getBooksList().size(), "Should be 3");
	}
	
	@Test
	void getNameTest() {
		b.setName("BarnesAndNoble");
		
		assertEquals("BarnesAndNoble", b.getName(), "Should be BarnesAndNoble");
		
	}
	
	@Test
	void setNameNullTest() {
	
		b.setName(null);
		
		assertEquals(null, b.getName(), "Should be null");
	}
	
	@Test 
	void setLocationTest() {
		b.setLocation("Waco");
		
		assertEquals("Waco", b.getLocation(), "Should be Waco");
	}
	
	@Test
	void setLociationNullTest() {
		b.setLocation(null);
		
		assertEquals(null, b.getLocation(), "Should be null location");
	}
	
	
	
}
