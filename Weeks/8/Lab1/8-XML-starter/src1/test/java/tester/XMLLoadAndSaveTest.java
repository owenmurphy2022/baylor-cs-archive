package tester;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.fail;

import java.io.FileNotFoundException;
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
import bookstores.XMLBookstoreUtils;


public class XMLLoadAndSaveTest {
	
	XMLBookstoreUtils bUtil = null;
	Bookstore bookstore = null;
	
	@BeforeEach
	void init() {
		bUtil = new XMLBookstoreUtils();
		bookstore = new Bookstore();
	}
	
	@Test
	void loadTest()  {
		
		try {
			bUtil.load("src1/test/resources/test-xmlLoadAndSave.xml");
		} catch (FileNotFoundException e) {
			// TODO Auto-generated catch block
			e.printStackTrace();
		}
	}
	
	@Test 
	void doSaveTest() {
		
		Book b = new Book();
		Book b1 = new Book();
		ArrayList<Book> list = new ArrayList<>();
		
		
		b1.setName("LOR");
		b1.setAuthor("J.R.R Tolkein");
		b1.setIsbn("123-123456789");
		try {
			b1.setPublishDate("1776-05-23T12:34:01");
		} catch (Exception e) {
			// TODO Auto-generated catch block
			e.printStackTrace();
		}
		
		b.setName("Fault In our Stars");
		b.setAuthor("John Green");
		b.setIsbn("123-123456789");
		try {
			b.setPublishDate("2020-01-10T12:34:01");
		} catch (Exception e) {
			// TODO Auto-generated catch block
			e.printStackTrace();
		}
		
		list.add(b);
		list.add(b1);
		
		
		bookstore.setBookList(list);
		bookstore.setLocation("Waco");
		bookstore.setName("Linda LivingStone");
		
		bUtil.doSave(bookstore);
	}
	
	
	

}
