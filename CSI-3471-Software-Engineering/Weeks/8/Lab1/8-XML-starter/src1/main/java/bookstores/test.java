package bookstores;

import java.io.IOException;

public class test {
	
	public static void main(String[] args) {
		
		Bookstore b = null;
		Bookstore b1 = null;
		XMLBookstoreUtils xmlbt = new XMLBookstoreUtils();
		
		System.out.println("\n\nTesting the XML load/save:");
		try {
			
			System.out.println("-------------------------");
			b = xmlbt.load("test-etalon.xml");
			//b = jaxbt.load("test-etalon.xml");
			System.out.println("-------------------------");
			//jaxbt.doSave(b);
			xmlbt.doSave(b);
			System.out.println("-------------------------");
			
		} catch (IOException e) {
			
			// TODO Auto-generated catch block
			e.printStackTrace();
		}
		
		CSVBookstoreUtils csv_b = new CSVBookstoreUtils();
		
		System.out.println("\n\nTesting the CSV load/save:");
		try {

			System.out.println("-------------------------");
			b = csv_b.load("test-etalon.csv");
			System.out.println("-------------------------");
			csv_b.doSave(b);
			System.out.println("-------------------------");
			
		} catch (IOException e) {
			
			// TODO Auto-generated catch block
			e.printStackTrace();
		}
		
		
		/* test XML -> CSV and Vice Versa */
		XMLBookstoreUtils xmlbt1 = new XMLBookstoreUtils();
		CSVBookstoreUtils csv_b1 = new CSVBookstoreUtils();
		
		System.out.println("\n\nTesting XML load and CSV save:");
		
		try {
			System.out.println("-------------------------");
			b = xmlbt1.load("test1.xml");
			System.out.println("-------------------------");
			b1 = csv_b1.load("test-xmlToCSV.csv");
			System.out.println("-------------------------");
			xmlbt1.doSave(b1);
			System.out.println("-------------------------");
			csv_b.doSave(b);
			System.out.println("-------------------------");
			
		} catch (IOException e) {
			
			// TODO Auto-generated catch block
			e.printStackTrace();
		}
		
		PromptXMLBookstoreUtils pxmlbt = new PromptXMLBookstoreUtils();
		System.out.println("\n\nTesting XML load + prompt + save:");
		
		try {
			
			// testing by reading in another sample file
			System.out.println("-------------------------");
			b = pxmlbt.load("test-promptXML.xml");
			System.out.println("-------------------------");
			pxmlbt.hook(b);
			System.out.println("-------------------------");
			pxmlbt.doSave(b);
			System.out.println("-------------------------");
			
		} catch (IOException e) {
			e.printStackTrace();
		}
		
		
		
	}
}
