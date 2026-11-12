package tester;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.fail;

import java.util.Date;

import org.junit.jupiter.api.AfterAll;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeAll;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Disabled;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvFileSource;

import bookstores.Book;
import bookstores.DateAdapter;

public class BookTest {

	
	protected Book book = null;

    @BeforeEach
    void init() {
			this.book = new Book();
    }

    @Test
    void setNameTest() {
    	book.setName("yoyo");
    	
    	assertEquals("yoyo", book.getName(), "name should be same");
    }
    
    @Test
    void setAuthorTest() {
    	book.setAuthor("Owen");
    	
    	assertEquals("Owen", book.getAuthor(), "author should be same");
    }
    
    @Test
    void setISBNTest() {
    	book.setIsbn("123-1234567890");
    	
    	assertEquals("123-1234567890", book.getIsbn(), "author should be same");
    }
    
    @Test
    void setDate() {
    	book.setPublishDate(new Date(1000));
    	
    	assertEquals(new Date(1000), book.getPublishDate(), "author should be same");
    }
    
    @Test
    void setPublishDateStrTest() throws Exception {
    	book.setPublishDate("1999-05-23T22:23:00");
    	
    	Date d = (new DateAdapter()).unmarshal("1999-05-23T22:23:00");
    	
    	assertEquals(d, book.getPublishDate(), "publish date should be same");
    }
    
    
	
}
