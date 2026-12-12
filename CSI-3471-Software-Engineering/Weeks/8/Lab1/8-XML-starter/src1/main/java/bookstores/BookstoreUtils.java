package bookstores;

import java.io.FileNotFoundException;
import java.io.FileReader;
import java.util.ArrayList;
import javax.xml.bind.JAXBContext;
import javax.xml.bind.JAXBException;
import javax.xml.bind.Unmarshaller;

public abstract class BookstoreUtils {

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

    public final void save(Bookstore bookstore) {
        bookstore = hook(bookstore);
        
        doSave(bookstore);
  
    }


    public abstract void doSave(Bookstore bookstore);

    // no "final" keyword means it is concrete (i.e. may be overridden by inherited class)
    public Bookstore hook(Bookstore bookstore) {

        // empty body just returns the bookstore
        return bookstore;
    }
	
}