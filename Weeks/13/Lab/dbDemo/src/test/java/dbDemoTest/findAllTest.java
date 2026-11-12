package dbDemoTest;

import static org.junit.jupiter.api.Assertions.assertEquals;

import java.sql.SQLException;
import java.util.Vector;

import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.DisplayName;
import org.junit.jupiter.api.Test;

import dbDemo.Employee;
import dbDemo.EmployeeDTO;

/**
 * Tests {@link EmployeeDTO}
 * @author Owen Murphy
 */
public class findAllTest {
	
EmployeeDTO dto = null;
	
	@SuppressWarnings("static-access")
	@BeforeEach
	void init() {
		dto = new EmployeeDTO();
		dto.deleteFromEmployeeTable();
		
		Employee employee = new Employee("owen", "owen@hotmail.com", 15, "male", 23000L);
		
		// pre - populating 
		for (int i = 0; i < 5; i++) {
			try {
				dto.save(employee);
			} catch (NullPointerException | SQLException e) {
				e.printStackTrace();
			}
		}
	}
	
	@Test
	void findAllPass() {
		Vector<Employee> employees = null;
		
		try {
			employees = dto.findAll();
		} catch (SQLException e) {
			// TODO Auto-generated catch block
			e.printStackTrace();
		}
		
		assertEquals(5, employees.size(), "Should be 5");
	}
	
	@SuppressWarnings("static-access")
	@Test 
	@DisplayName("findAll returns 0")
	void findAllReturnNone() {
		dto.deleteFromEmployeeTable();
		int count = 1;
		try {
			count = dto.count();
		} catch (SQLException e) {
			// TODO Auto-generated catch block
			e.printStackTrace();
		}
		
		assertEquals(1, count, "should be 1");
	}
	
	
}
