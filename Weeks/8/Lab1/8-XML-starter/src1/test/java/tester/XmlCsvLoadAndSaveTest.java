package tester;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.fail;

import java.io.FileNotFoundException;
import java.io.IOException;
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
import bookstores.CSVBookstoreUtils;
import bookstores.DateAdapter;
import bookstores.XMLBookstoreUtils;

public class XmlCsvLoadAndSaveTest {
	
	XMLBookstoreUtils xmlbt1 = null;
	CSVBookstoreUtils csv_b1 = null;
	Bookstore bookstore = null;
	
	@BeforeEach
	void init() {
		xmlbt1 = new XMLBookstoreUtils();
		csv_b1 = new CSVBookstoreUtils();
	}
	
	@Test 
	void xmlLoadCsvSaveTest() {
		try {
			bookstore = xmlbt1.load("src1/test/resources/xmlLoadCsvSaveInputFile.xml");
		} catch (FileNotFoundException e) {
			// TODO Auto-generated catch block
			e.printStackTrace();
		}
		
		csv_b1.doSave(bookstore);
	}
	
	@Test
	void csvLoadXmlSaveTest() {
		try {
			bookstore = csv_b1.load("src1/test/resources/csvLoadXmlSaveInput.csv");
		} catch (FileNotFoundException e) {
			// TODO Auto-generated catch block
			e.printStackTrace();
		}
		
		xmlbt1.doSave(bookstore);
	}
	

}
