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
import bookstores.CSVBookstoreUtils;
import bookstores.DateAdapter;
import bookstores.XMLBookstoreUtils;

public class CSVLoadAndSaveTest {

	CSVBookstoreUtils csv_b = new CSVBookstoreUtils();
	Bookstore bookstore = null;
	
	@BeforeEach
	void init() {
		csv_b = new CSVBookstoreUtils();
	}
	
	@Test
	void loadTest() {
		
		try {
			csv_b.load("src1/test/resources/csvLoadAndSaveTest.csv");
		} catch (FileNotFoundException e) {
			e.printStackTrace();
		}
	}
	
	@Test 
	void doSaveTest() {
		
		try {
			bookstore = csv_b.load("src1/test/resources/csvLoadAndSaveTest.csv");
		} catch (FileNotFoundException e) {
			e.printStackTrace();
		}
		
		csv_b.doSave(bookstore);
		
	
	}
	
}
