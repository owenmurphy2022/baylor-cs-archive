package bookstores;

import java.io.IOException;

public class test {
	public static void main(String[] agrs) {
		Bookstore b = null;
		JAXBBookstoreTools jaxbt = new JAXBBookstoreTools();
		try {
			b = jaxbt.load("test-etalon.xml");
			System.out.print(b.getLocation());
			jaxbt.doSave(b);
		} catch (IOException e) {

			e.printStackTrace();
		}
	}
}
