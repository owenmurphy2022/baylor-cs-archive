package tester;


import java.io.FileNotFoundException;


import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;

import bookstores.Bookstore;
import bookstores.PromptXMLBookstoreUtils;

public class XMLLoadPromptSaveTest {
	
	PromptXMLBookstoreUtils pxmlbt = null;
	Bookstore bookstore = null;
	
	@BeforeEach
	void init() {
		pxmlbt = new PromptXMLBookstoreUtils();
	}
	
	@Test
	void loadTest() {
		
		try {
			bookstore = pxmlbt.load("src1/test/resources/promptxml.xml");
		} catch (FileNotFoundException e) {
			// TODO Auto-generated catch block
			e.printStackTrace();
		}
		
		bookstore = pxmlbt.hook(bookstore);
		
		pxmlbt.doSave(bookstore);
	}
}
