package bookstores;

import java.io.BufferedReader;
import java.io.BufferedWriter;
import java.io.File;
import java.io.FileNotFoundException;
import java.io.FileReader;
import java.io.FileWriter;
import java.io.IOException;
import java.util.ArrayList;
import java.util.Scanner;

public class CSVBookstoreUtils extends BookstoreUtils {
	
	@Override 
	public void doSave(Bookstore bookstore) {
		
		BufferedWriter writer = null;
		
		try {
			
			writer = new BufferedWriter(new FileWriter(new File("output-CSV.csv")));
			
			writer.write(bookstore.getName() + '\n');
			writer.write(bookstore.getLocation() + '\n');
			writer.write("author,title,publisher,isbn\n");
			
			
			// write to System.out
			System.out.println(bookstore.getName() + " loacted in " + bookstore.getLocation());
			System.out.println("Books are:");
			
			for (Book book : bookstore.getBooksList()) {
				System.out.println(book.getName() + " from "
	                    + book.getAuthor() + " publishDate is " 
						+ book.getPublishDate() + " has isbn #: " 
	                    + book.getIsbn());
				writer.write(book.getAuthor() + "," +
						book.getName() + "," +
						book.getPublishDate() + "," +
						book.getIsbn() + '\n');
			}
			
		} catch (IOException e) {
			e.printStackTrace();
			System.out.println("Error");
		} finally {
			if (writer != null) {
				try { 
					writer.close();
				} catch (IOException e) {
					System.err.println(e.getLocalizedMessage());
				}
			}
		}
		
		
	}
	
	public Bookstore load(String file) throws FileNotFoundException {
		Bookstore bookstore = new Bookstore();	// hold bookstore info
		ArrayList<Book> list = new ArrayList<>();	// holds list of book objects
		String line = null;	// holds line of csv
		String []split; 	// holds csv values
		
		// create scanner to read each line
		
		BufferedReader reader = null;
		
		try {
			reader = new BufferedReader(new FileReader(new File(file)));
			
			line = reader.readLine();
			
			bookstore.setName(line);
			
			line = reader.readLine();
			
			bookstore.setLocation(line);
			
			// throw away the csv title line
			line = reader.readLine();
			
			
			while ((line = reader.readLine()) != null) {
				Book book = new Book();
				
				split = line.split(",");
				
				book.setAuthor(split[0]);
				book.setName(split[1]);
				
				
				// set publish date
				try {
					book.setPublishDate(split[2]);
				} catch (Exception e) {
					// TODO Auto-generated catch block
					e.printStackTrace();
				}
				book.setIsbn(split[3]);
				
				list.add(book);
			}
			
		} catch (IOException e) {
			e.printStackTrace();
		} finally {
			if (reader != null) {
				try {
					reader.close();
				} catch (IOException e) {
					e.printStackTrace();
				}
			}
		}
		
		
		bookstore.setBookList(list);
		
		System.out.println(bookstore.getName() + " located in " + bookstore.getLocation());
		System.out.println("Books are:");
		
		for (Book book : bookstore.getBooksList()) {
			System.out.println(book.getName() + " from "
                    + book.getAuthor() + " publishDate is " 
					+ book.getPublishDate() + " has isbn #: " 
                    + book.getIsbn());
		}

		
		return bookstore;
	}
}
