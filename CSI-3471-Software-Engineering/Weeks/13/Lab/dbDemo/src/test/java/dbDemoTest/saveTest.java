package dbDemoTest;

import static org.junit.jupiter.api.Assertions.assertThrows;

import java.sql.SQLException;

import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;

import dbDemo.Employee;
import dbDemo.EmployeeDTO;

/**
 * Tests {@link EmployeeDTO}
 * @author Owen Murphy
 */
public class saveTest {
	
	EmployeeDTO dto;
	

	@BeforeEach
    void init() {
		dto = new EmployeeDTO();
		
    }
	
	@Test
	void insertNonNULLEmployee() {

		
		
		Employee e = new Employee("owen", "owen@hotmail.com", 15, "male", 23000L);
		
		try {
			dto.save(e);
		} catch (SQLException e1) {
			e1.printStackTrace();
		}
	}
	
	@Test
	void insertNullEmployee() {
		Employee e = null;
		
		assertThrows(NullPointerException.class, () -> {
			dto.save(e);
		});
	}
}
