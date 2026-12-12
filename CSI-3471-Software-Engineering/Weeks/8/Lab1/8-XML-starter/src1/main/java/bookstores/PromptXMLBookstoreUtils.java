package bookstores;

import java.io.BufferedReader;
import java.io.FileInputStream;
import java.io.FileNotFoundException;
import java.io.IOException;
import java.io.InputStream;
import java.io.InputStreamReader;
import java.nio.charset.StandardCharsets;
import java.util.Date;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

public class PromptXMLBookstoreUtils extends XMLBookstoreUtils {

	/*
	 * This function does not seem useful to use considering we have a "load" that only takes in a string.
	 */
	public InputStream getInputStream(String file) {
		InputStream fileStream = null;
		try {
			fileStream = new FileInputStream(file);
		} catch (FileNotFoundException e) {
			// TODO Auto-generated catch block
			e.printStackTrace();
		}
		return fileStream;
	}
	
	
	@Override
	public Bookstore hook(Bookstore bookstore) {
		
		// variable declaration
		String author = null;
		String name = null;
		Date publishDate = null;
		String isbn = null;
		
		System.out.println("Create a Book");
		
		author = validateInputLength("Enter author: ");
		System.out.println("author: " + author);
		name = validateInputLength("Enter Name: ");
		System.out.println("name: " + name);
		publishDate = validateInputDate("Enter Date, format: yyyy-MM-dd'T'HH:mm:ss, example can be \"1995-05-31T13:21:58\"");
		System.out.println("date: " + publishDate);
		isbn = validateISBN("Enter isbn, example can be \"978-0261103252\"");
		
		Book book = new Book();
		book.setAuthor(author);
		book.setName(name);
		book.setPublishDate(publishDate);
		book.setIsbn(isbn);
		
		bookstore.getBooksList().add(book);
		
		System.out.println("Successfully add this book to the library :)");
			
		return bookstore;
	}
	
	public String validateISBN(String prompt) {

		Boolean validISBN = false;
		String isbn = null;
		
		String regex = "^(?=(?:\\D*\\d){10}(?:(?:\\D*\\d){3})?$)[\\d-]+$";
		
		
		do {
			Pattern pattern = Pattern.compile(regex);
			
			// get ISBN from user
			isbn = validateInputLength(prompt);
			
			// validating ISBN
			Matcher matcher = pattern.matcher(isbn);
			validISBN = matcher.matches();
			
			if (!validISBN) {
				System.out.println("ISBN was invalid valid format");
			}
			
		} while (!validISBN);
		
		return isbn;
		
	}
	
	public Date validateInputDate(String prompt) {
		
		Boolean validDate = false;
		Date date = null;
		String stringDate = null;
		
		String regex = "^(\\d{4})\\D?(0[1-9]|1[0-2])\\D?([12]\\d|0[1-9]|3[01])(\\D?([01]\\d|2[0-3])\\D?([0-5]\\d)\\D?([0-5]\\d)?\\D?(\\d{3})?)?$";
	    Pattern p = Pattern.compile(regex);
		
		do {
		    stringDate = validateInputLength(prompt);
		    Matcher m = p.matcher(stringDate);
		    validDate = m.matches();
		    
		    if (!validDate) {
				System.out.println("date was not valid format");
			}
		} while(!validDate);
	    
	    try {
	    	date = (new DateAdapter()).unmarshal(stringDate);
	    } catch(Exception e) {
	    	e.printStackTrace();
	    }
	    
	    return date;
	}
	
	public String validateInputLength(String prompt) {
		String str = null;
		// another option for reading in
		//Console c = System.console();
		int MAX_CHAR = 100;
		
		BufferedReader reader = new BufferedReader(new InputStreamReader(System.in, StandardCharsets.UTF_8));
		
		do {
			
			System.out.println(prompt);
			
			try {
				str = reader.readLine();
			} catch (IOException e) {
				// TODO Auto-generated catch block
				e.printStackTrace();
			}
			
			if (str.length() > MAX_CHAR) {
				System.out.println("Max char count is 100");
			}
		
		} while (str.length() > MAX_CHAR);
		
		return str;
	}
}
