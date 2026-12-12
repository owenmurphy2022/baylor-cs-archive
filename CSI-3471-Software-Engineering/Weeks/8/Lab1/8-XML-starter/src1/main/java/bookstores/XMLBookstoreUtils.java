package bookstores;

import java.io.File;
import java.io.FileNotFoundException;
import java.io.FileReader;
import java.util.ArrayList;

import javax.xml.bind.JAXBContext;
import javax.xml.bind.JAXBException;
import javax.xml.bind.Unmarshaller;
import javax.xml.bind.Marshaller;

public class XMLBookstoreUtils extends BookstoreUtils {
	
	
	public Bookstore load(String file) throws FileNotFoundException {
		Bookstore bookstore = null;
		
		
		try { 
			JAXBContext context = JAXBContext.newInstance(bookstores.Bookstore.class);
			
			Unmarshaller um = context.createUnmarshaller();
			
			bookstore = (Bookstore) um.unmarshal(new FileReader(file));
			
			ArrayList<Book> list = bookstore.getBooksList();
			
			System.out.println(bookstore.getName() + " located in " + bookstore.getLocation());
			System.out.println("Books are:");
			for (Book book : list) {
				System.out.println(book.getName() + " from "
	                    + book.getAuthor() + " publishDate is " 
						+ book.getPublishDate() + " has isbn #: " 
	                    + book.getIsbn());
			}
			
		} catch (JAXBException e) {
			
			e.printStackTrace();
		}
		
		return bookstore;
		
	}
	
	
	@Override
	public void doSave(Bookstore bookstore) {
		try {
			
			JAXBContext context = JAXBContext.newInstance(bookstores.Bookstore.class);
			
			Marshaller m = context.createMarshaller();
			
			m.setProperty("com.sun.xml.bind.xmlDeclaration", Boolean.FALSE);
			m.setProperty(Marshaller.JAXB_FORMATTED_OUTPUT, Boolean.TRUE);
			
			// write to system.out
			m.marshal(bookstore, System.out);
			
			// write to file
			m.marshal(bookstore, new File("output-JAXB.xml"));
		
			
		} catch (JAXBException e) {
			e.printStackTrace();
		}
	}
}



/*
JAXBBookstoreTools.java

package bookstores;

import java.io.File;
import java.io.FileNotFoundException;
import java.io.FileReader;
import java.util.ArrayList;
/*
JAXB - Java Architecture for XML Binding. provides mechanism to write Java objects
into XML and read XML as objects. Simply put, used to convert Java objects into XML
vice-versa
 *
import javax.xml.bind.JAXBContext;
import javax.xml.bind.JAXBException;
import javax.xml.bind.Marshaller;
import javax.xml.bind.Unmarshaller;

public class JAXBBookstoreTools {
	public Bookstore load(String s) throws FileNotFoundException {
		Bookstore bookstore = null;
		try {
			
			// creates new instance of JAXBContent
			JAXBContext context = JAXBContext.newInstance(bookstores.Bookstore.class);
			
			// Unmarshaller governs process of deserializing XML data into newly created Java
			// content trees, optionally validating the XML data
			Unmarshaller um = context.createUnmarshaller();
			
			// unmarshal a global XML root and its data
			bookstore = (Bookstore) um.unmarshal(new FileReader(s));
			
			// get the list of books
	        ArrayList<Book> list = bookstore.getBooksList();
	        
	        // print the list of books
	        for (Book book : list) {
	            System.out.println("Book: " + book.getName() + " from "
	                    + book.getAuthor());
	        }
		} catch (JAXBException e) {
			e.printStackTrace();
        }
		return bookstore;
	}
	void doSave(Bookstore b) {
		try {
			JAXBContext context = JAXBContext.newInstance(bookstores.Bookstore.class);
	        Marshaller m = context.createMarshaller();
	        m.setProperty("com.sun.xml.bind.xmlDeclaration", Boolean.FALSE);
	        m.setProperty(Marshaller.JAXB_FORMATTED_OUTPUT, Boolean.TRUE);

	        // Write to System.out
	        m.marshal(b, System.out);

	        // Write to File
	        m.marshal(b, new File("output-JAXB.xml"));
		} catch (JAXBException e) {
			e.printStackTrace();
		}
		
	}
	
}

 */
	