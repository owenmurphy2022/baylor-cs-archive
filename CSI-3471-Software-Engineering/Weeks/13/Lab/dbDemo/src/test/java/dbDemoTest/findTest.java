package dbDemoTest;

import static org.junit.jupiter.api.Assertions.assertEquals;

import java.sql.SQLException;
import java.util.Set;

import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;

import dbDemo.Employee;
import dbDemo.EmployeeDTO;

/**
 * Tests {@link EmployeeDTO}
 * @author Owen Murphy
 */
public class findTest {
	
	EmployeeDTO dto;
	

	@SuppressWarnings("static-access")
	@BeforeEach
    void init() {
		dto = new EmployeeDTO();
		dto.deleteFromEmployeeTable();
    }
	
	@Test
	void findEmailLike() {
		String query = "EMAIL LIKE '%gmail.com' AND SALARY < 1000";
		
		try {
			dto.save(new Employee("Owen", "owen@gmail.com", 3, "male", 323L));
		} catch (NullPointerException | SQLException e) {
			// TODO Auto-generated catch block
			e.printStackTrace();
		}
		
		Set<Employee> set = null;
		try {
			set = dto.find(query);
		} catch (SQLException e) {
			// TODO Auto-generated catch block
			e.printStackTrace();
		}
		
		
		assertEquals(1, set.size(), "Should be 1");
	}
	
	@Test
	void findNone() {
		String query = "EMAIL LIKE '%gmail.com' AND SALARY < 1000";
		
		Set<Employee> set = null;
		try {
			set = dto.find(query);
		} catch (SQLException e) {
			// TODO Auto-generated catch block
			e.printStackTrace();
		}
		
		assertEquals(0, set.size(), "Should be 0");
	}
}